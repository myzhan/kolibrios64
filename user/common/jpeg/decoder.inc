; Generated native x86-64 assembly.
jpeg_abort:
        mov rax, qword[rdi + 8]
        test rax, rax
        je ijg_jcomapi_LBB0_5
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push 1
        pop rsi
        call qword[rax + 72]
        cmp dword[rbx + 32], 0
        je ijg_jcomapi_LBB0_3
        mov dword[rbx + 36], 200
        and qword[rbx + 408], 0
        jmp ijg_jcomapi_LBB0_4
ijg_jcomapi_LBB0_3:
        mov dword[rbx + 36], 100
ijg_jcomapi_LBB0_4:
        add rsp, 8
        pop rbx
        pop rbp
ijg_jcomapi_LBB0_5:
        ret
jpeg_destroy:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        test rax, rax
        je ijg_jcomapi_LBB1_2
        mov rdi, rbx
        call qword[rax + 80]
ijg_jcomapi_LBB1_2:
        and qword[rbx + 8], 0
        and dword[rbx + 36], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
jpeg_alloc_quant_table:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 8]
        mov edx, 132
        xor esi, esi
        call qword[rax]
        and dword[rax + 128], 0
        pop rbp
        ret
jpeg_alloc_huff_table:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 8]
        mov edx, 280
        xor esi, esi
        call qword[rax]
        and dword[rax + 276], 0
        pop rbp
        ret
jpeg_std_huff_table:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        xor r13d, r13d
        test esi, esi
        sete r13b
        shl r13d, 5
        lea rax, [r13 + 232]
        add r13, 160
        cmp dword[rdi + 32], 0
        cmovne r13, rax
        cmp edx, 1
        je ijg_jcomapi_LBB4_8
        test edx, edx
        jne ijg_jcomapi_LBB4_9
        test esi, esi
        lea rax, [jpeg_std_huff_table.bits_ac_luminance]
        lea r15, [jpeg_std_huff_table.bits_dc_luminance]
        cmove r15, rax
        lea rax, [jpeg_std_huff_table.val_ac_luminance]
        lea rcx, [jpeg_std_huff_table.val_dc_luminance]
        jmp ijg_jcomapi_LBB4_3
ijg_jcomapi_LBB4_8:
        test esi, esi
        lea rax, [jpeg_std_huff_table.bits_ac_chrominance]
        lea r15, [jpeg_std_huff_table.bits_dc_chrominance]
        cmove r15, rax
        lea rax, [jpeg_std_huff_table.val_ac_chrominance]
        lea rcx, [jpeg_std_huff_table.val_dc_chrominance]
ijg_jcomapi_LBB4_3:
        cmove rcx, rax
        mov qword[rbp - 48], rcx
        add r13, rbx
        mov r14d, edx
        mov r12, qword[r13 + 8*r14]
        test r12, r12
        jne ijg_jcomapi_LBB4_5
        mov rax, qword[rbx + 8]
        mov edx, 280
        mov rdi, rbx
        xor esi, esi
        call qword[rax]
        mov r12, rax
        and dword[rax + 276], 0
        mov qword[r13 + 8*r14], rax
ijg_jcomapi_LBB4_5:
        push 17
        pop rdx
        mov rdi, r12
        mov rsi, r15
        call memcpy
        xor eax, eax
        xor r13d, r13d
ijg_jcomapi_LBB4_6:
        cmp rax, 16
        je ijg_jcomapi_LBB4_10
        movzx ecx, byte[r15 + rax + 1]
        add r13d, ecx
        inc rax
        jmp ijg_jcomapi_LBB4_6
ijg_jcomapi_LBB4_10:
        cmp r13d, 257
        jb ijg_jcomapi_LBB4_12
        mov rax, qword[rbx]
        mov dword[rax + 40], 9
        mov rdi, rbx
        call qword[rax]
        jmp ijg_jcomapi_LBB4_13
ijg_jcomapi_LBB4_12:
        test r13d, r13d
        je ijg_jcomapi_LBB4_14
ijg_jcomapi_LBB4_13:
        lea rdi, [r12 + 17]
        mov edx, r13d
        mov rsi, qword[rbp - 48]
        call memcpy
ijg_jcomapi_LBB4_14:
        and dword[r12 + 276], 0
        jmp ijg_jcomapi_LBB4_15
ijg_jcomapi_LBB4_9:
        mov rax, qword[rbx]
        mov dword[rax + 40], 52
        mov dword[rax + 44], edx
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
        xor r12d, r12d
ijg_jcomapi_LBB4_15:
        mov rax, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
jpeg_std_huff_table.bits_dc_luminance:
        db 0,0,1,5,1,1,1,1,1,1,0,0,0,0,0,0,0
jpeg_std_huff_table.val_dc_luminance:
        db 0,1,2,3,4,5,6,7,8,9,10,11
        align 16
jpeg_std_huff_table.bits_dc_chrominance:
        db 0,0,3,1,1,1,1,1,1,1,1,1,0,0,0,0,0
jpeg_std_huff_table.val_dc_chrominance:
        db 0,1,2,3,4,5,6,7,8,9,10,11
        align 16
jpeg_std_huff_table.bits_ac_luminance:
        db 0,0,2,1,3,3,2,4,3,5,5,4,4,0,0,1,125
        align 16
jpeg_std_huff_table.val_ac_luminance:
        db 1,2,3,0,4,17,5,18,33,49,65,6,19,81,97,7,34,113,20,50,129,145,161,8,35,66,177,193,21,82,209,240,36,51,98,114,130,9,10,22,23,24,25,26,37,38,39,40,41,42,52,53,54,55,56,57,58,67,68,69,70,71,72,73,74,83,84,85,86,87,88,89,90,99,100,101,102,103,104,105,106,115,116,117,118,119,120,121,122,131,132,133,134,135,136,137,138,146,147,148,149,150,151,152,153,154,162,163,164,165,166,167,168,169,170,178,179,180,181,182,183,184,185,186,194,195,196,197,198,199,200,201,202,210,211,212,213,214,215,216,217,218,225,226,227,228,229,230,231,232,233,234,241,242,243,244,245,246,247,248,249,250
        align 16
jpeg_std_huff_table.bits_ac_chrominance:
        db 0,0,2,1,2,4,4,3,4,7,5,4,4,0,1,2,119
        align 16
jpeg_std_huff_table.val_ac_chrominance:
        db 0,1,2,3,17,4,5,33,49,6,18,65,81,7,97,113,19,34,50,129,8,20,66,145,161,177,193,9,35,51,82,240,21,98,114,209,10,22,36,52,225,37,241,23,24,25,26,38,39,40,41,42,53,54,55,56,57,58,67,68,69,70,71,72,73,74,83,84,85,86,87,88,89,90,99,100,101,102,103,104,105,106,115,116,117,118,119,120,121,122,130,131,132,133,134,135,136,137,138,146,147,148,149,150,151,152,153,154,162,163,164,165,166,167,168,169,170,178,179,180,181,182,183,184,185,186,194,195,196,197,198,199,200,201,202,210,211,212,213,214,215,216,217,218,226,227,228,229,230,231,232,233,234,242,243,244,245,246,247,248,249,250
; Generated native x86-64 assembly.
jpeg_CreateDecompress:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdx
        mov rbx, rdi
        and qword[rdi + 8], 0
        cmp esi, 90
        je ijg_jdapimin_LBB0_2
        mov rax, qword[rbx]
        mov rcx, 386547056653
        mov qword[rax + 40], rcx
        mov rax, qword[rbx]
        mov dword[rax + 48], esi
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdapimin_LBB0_2:
        cmp r14, 664
        je ijg_jdapimin_LBB0_4
        mov rax, qword[rbx]
        mov rcx, 2851858284566
        mov qword[rax + 40], rcx
        mov rax, qword[rbx]
        mov dword[rax + 48], r14d
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdapimin_LBB0_4:
        mov r14, qword[rbx]
        mov r15, qword[rbx + 24]
        mov edx, 664
        mov rdi, rbx
        xor esi, esi
        call memset
        mov qword[rbx], r14
        mov qword[rbx + 24], r15
        mov dword[rbx + 32], 1
        mov rdi, rbx
        call jinit_memory_mgr
        and qword[rbx + 16], 0
        and qword[rbx + 40], 0
        push 25
        pop rax
ijg_jdapimin_LBB0_5:
        cmp rax, 29
        je ijg_jdapimin_LBB0_6
        and qword[rbx + 8*rax], 0
        inc rax
        jmp ijg_jdapimin_LBB0_5
ijg_jdapimin_LBB0_6:
        push 33
        pop rax
ijg_jdapimin_LBB0_7:
        cmp rax, 37
        je ijg_jdapimin_LBB0_9
        and qword[rbx + 8*rax - 32], 0
        and qword[rbx + 8*rax], 0
        inc rax
        jmp ijg_jdapimin_LBB0_7
ijg_jdapimin_LBB0_9:
        and qword[rbx + 408], 0
        mov rdi, rbx
        call jinit_marker_reader
        mov rdi, rbx
        call jinit_input_controller
        mov dword[rbx + 36], 200
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
jpeg_destroy_decompress:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp jpeg_destroy
jpeg_abort_decompress:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp jpeg_abort
jpeg_read_header:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        mov ecx, eax
        and ecx, -2
        cmp ecx, 200
        je ijg_jdapimin_LBB3_2
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdapimin_LBB3_2:
        mov rdi, rbx
        call jpeg_consume_input
        mov r15d, eax
        cmp eax, 2
        jne ijg_jdapimin_LBB3_6
        test r14d, r14d
        je ijg_jdapimin_LBB3_5
        mov rax, qword[rbx]
        mov dword[rax + 40], 53
        mov rdi, rbx
        call qword[rax]
ijg_jdapimin_LBB3_5:
        mov rdi, rbx
        call jpeg_abort
ijg_jdapimin_LBB3_6:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
ijg_jdapimin_LCPI4_0:
        dd 0
        dd 0
        dd 0
        dd 1
ijg_jdapimin_LCPI4_1:
        dd 1
        dd 0
        dd 2
        dd 0
ijg_jdapimin_LCPI4_2:
        dd 256
        dd 0
        dd 0
        dd 0
        align 4
ijg_jdapimin_LCPI4_3:
        dd 256
jpeg_consume_input:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        lea ecx, [rax - 203]
        cmp ecx, 6
        jb ijg_jdapimin_LBB4_14
        cmp eax, 210
        je ijg_jdapimin_LBB4_14
        push 1
        pop r14
        cmp eax, 201
        je ijg_jdapimin_LBB4_6
        cmp eax, 202
        je ijg_jdapimin_LBB4_26
        cmp eax, 200
        jne ijg_jdapimin_LBB4_15
        mov rax, qword[rbx + 608]
        mov rdi, rbx
        call qword[rax + 8]
        mov rax, qword[rbx + 40]
        mov rdi, rbx
        call qword[rax + 16]
        mov dword[rbx + 36], 201
ijg_jdapimin_LBB4_6:
        mov rax, qword[rbx + 608]
        mov rdi, rbx
        call qword[rax]
        cmp eax, 1
        jne ijg_jdapimin_LBB4_27
        mov r12d, dword[rbx + 56]
        cmp r12d, 1
        je ijg_jdapimin_LBB4_21
        cmp r12d, 4
        je ijg_jdapimin_LBB4_16
        cmp r12d, 3
        jne ijg_jdapimin_LBB4_22
        mov rdx, qword[rbx + 304]
        mov eax, dword[rdx]
        mov ecx, dword[rdx + 96]
        mov edx, dword[rdx + 192]
        mov esi, eax
        xor esi, 1
        mov edi, ecx
        xor edi, 2
        or edi, esi
        mov r8d, edx
        xor r8d, 3
        push 2
        pop r15
        push 3
        pop r12
        or r8d, edi
        je ijg_jdapimin_LBB4_25
        mov edi, ecx
        xor edi, 34
        or esi, edi
        mov edi, edx
        xor edi, 35
        or edi, esi
        jne ijg_jdapimin_LBB4_23
        push 7
        jmp ijg_jdapimin_LBB4_13
ijg_jdapimin_LBB4_14:
        mov rax, qword[rbx + 608]
        mov rdi, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp qword[rax]
ijg_jdapimin_LBB4_15:
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
        xor eax, eax
        jmp ijg_jdapimin_LBB4_27
ijg_jdapimin_LBB4_16:
        push 4
        pop r15
        cmp dword[rbx + 388], 0
        je ijg_jdapimin_LBB4_24
        movzx eax, byte[rbx + 392]
        test eax, eax
        je ijg_jdapimin_LBB4_24
        cmp eax, 2
        je ijg_jdapimin_LBB4_20
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 116
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
ijg_jdapimin_LBB4_20:
        push 5
ijg_jdapimin_LBB4_13:
        pop r12
        jmp ijg_jdapimin_LBB4_25
ijg_jdapimin_LBB4_21:
        mov r15d, r12d
        jmp ijg_jdapimin_LBB4_25
ijg_jdapimin_LBB4_22:
        xor r12d, r12d
        xor r15d, r15d
        jmp ijg_jdapimin_LBB4_25
ijg_jdapimin_LBB4_23:
        mov esi, eax
        xor esi, 82
        mov edi, ecx
        xor edi, 71
        or edi, esi
        mov esi, edx
        xor esi, 66
        or esi, edi
        jne ijg_jdapimin_LBB4_28
ijg_jdapimin_LBB4_24:
        mov r12d, r15d
ijg_jdapimin_LBB4_25:
        mov dword[rbx + 60], r12d
        mov dword[rbx + 64], r15d
        mov eax, dword[rbx + 556]
        mov dword[rbx + 68], eax
        mov dword[rbx + 72], eax
        mov rax, 4607182418800017408
        mov qword[rbx + 80], rax
        movaps xmm0, dqword[ijg_jdapimin_LCPI4_0]
        movups dqword[rbx + 88], xmm0
        movaps xmm0, dqword[ijg_jdapimin_LCPI4_1]
        movups dqword[rbx + 104], xmm0
        and qword[rbx + 160], 0
        movss xmm0, dword[ijg_jdapimin_LCPI4_3]
        movups dqword[rbx + 120], xmm0
        mov dword[rbx + 36], 202
ijg_jdapimin_LBB4_26:
        mov eax, r14d
ijg_jdapimin_LBB4_27:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdapimin_LBB4_28:
        mov esi, eax
        xor esi, 114
        mov edi, ecx
        xor edi, 103
        or edi, esi
        mov esi, edx
        xor esi, 98
        or esi, edi
        jne ijg_jdapimin_LBB4_30
        push 6
        jmp ijg_jdapimin_LBB4_13
ijg_jdapimin_LBB4_30:
        cmp dword[rbx + 376], 0
        jne ijg_jdapimin_LBB4_25
        cmp dword[rbx + 388], 0
        je ijg_jdapimin_LBB4_35
        movzx eax, byte[rbx + 392]
        test eax, eax
        je ijg_jdapimin_LBB4_24
        cmp eax, 1
        je ijg_jdapimin_LBB4_25
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 116
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
        jmp ijg_jdapimin_LBB4_25
ijg_jdapimin_LBB4_35:
        mov r8, qword[rbx]
        mov dword[r8 + 44], eax
        mov dword[r8 + 48], ecx
        mov dword[r8 + 52], edx
        mov dword[r8 + 40], 113
        push 1
        pop rsi
        mov rdi, rbx
        call qword[r8 + 8]
        jmp ijg_jdapimin_LBB4_25
jpeg_input_complete:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        lea ecx, [rax - 211]
        cmp ecx, -12
        ja ijg_jdapimin_LBB5_2
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdapimin_LBB5_2:
        mov rax, qword[rbx + 608]
        mov eax, dword[rax + 36]
        add rsp, 8
        pop rbx
        pop rbp
        ret
jpeg_has_multiple_scans:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        lea ecx, [rax - 211]
        cmp ecx, -10
        ja ijg_jdapimin_LBB6_2
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdapimin_LBB6_2:
        mov rax, qword[rbx + 608]
        mov eax, dword[rax + 32]
        add rsp, 8
        pop rbx
        pop rbp
        ret
jpeg_finish_decompress:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        lea ecx, [rax - 205]
        cmp ecx, 1
        ja ijg_jdapimin_LBB7_5
        cmp dword[rbx + 88], 0
        je ijg_jdapimin_LBB7_2
ijg_jdapimin_LBB7_5:
        cmp eax, 210
        je ijg_jdapimin_LBB7_9
        cmp eax, 207
        je ijg_jdapimin_LBB7_7
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
        jmp ijg_jdapimin_LBB7_9
ijg_jdapimin_LBB7_2:
        mov eax, dword[rbx + 168]
        cmp eax, dword[rbx + 140]
        jae ijg_jdapimin_LBB7_4
        mov rax, qword[rbx]
        mov dword[rax + 40], 69
        mov rdi, rbx
        call qword[rax]
ijg_jdapimin_LBB7_4:
        mov rax, qword[rbx + 576]
        mov rdi, rbx
        call qword[rax + 8]
ijg_jdapimin_LBB7_7:
        mov dword[rbx + 36], 210
ijg_jdapimin_LBB7_9:
        mov rax, qword[rbx + 608]
        cmp dword[rax + 36], 0
        jne ijg_jdapimin_LBB7_12
        mov rdi, rbx
        call qword[rax]
        test eax, eax
        jne ijg_jdapimin_LBB7_9
        xor eax, eax
        jmp ijg_jdapimin_LBB7_13
ijg_jdapimin_LBB7_12:
        mov rax, qword[rbx + 40]
        mov rdi, rbx
        call qword[rax + 48]
        mov rdi, rbx
        call jpeg_abort
        push 1
        pop rax
ijg_jdapimin_LBB7_13:
        add rsp, 8
        pop rbx
        pop rbp
        ret
; Generated native x86-64 assembly.
jpeg_start_decompress:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        cmp eax, 204
        je ijg_jdapistd_LBB0_17
        cmp eax, 203
        je ijg_jdapistd_LBB0_6
        cmp eax, 202
        jne ijg_jdapistd_LBB0_16
        mov rdi, rbx
        call jinit_master_decompress
        cmp dword[rbx + 88], 0
        je ijg_jdapistd_LBB0_5
        mov dword[rbx + 36], 207
        jmp ijg_jdapistd_LBB0_18
ijg_jdapistd_LBB0_16:
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
        jmp ijg_jdapistd_LBB0_17
ijg_jdapistd_LBB0_5:
        mov dword[rbx + 36], 203
ijg_jdapistd_LBB0_6:
        mov rax, qword[rbx + 608]
        cmp dword[rax + 32], 0
        je ijg_jdapistd_LBB0_15
        mov rcx, qword[rbx + 16]
ijg_jdapistd_LBB0_8:
        test rcx, rcx
        je ijg_jdapistd_LBB0_10
        mov rdi, rbx
        call qword[rcx]
ijg_jdapistd_LBB0_10:
        mov rax, qword[rbx + 608]
        mov rdi, rbx
        call qword[rax]
        test eax, eax
        je ijg_jdapistd_LBB0_19
        cmp eax, 2
        je ijg_jdapistd_LBB0_15
        mov rcx, qword[rbx + 16]
        test rcx, rcx
        sete dl
        and eax, -3
        cmp eax, 1
        setne al
        or al, dl
        jne ijg_jdapistd_LBB0_8
        mov rdx, qword[rcx + 8]
        mov rax, qword[rcx + 16]
        inc rdx
        mov qword[rcx + 8], rdx
        cmp rdx, rax
        jl ijg_jdapistd_LBB0_8
        mov edx, dword[rbx + 432]
        add rax, rdx
        mov qword[rcx + 16], rax
        jmp ijg_jdapistd_LBB0_8
ijg_jdapistd_LBB0_15:
        mov eax, dword[rbx + 172]
        mov dword[rbx + 180], eax
ijg_jdapistd_LBB0_17:
        mov rdi, rbx
        call ijg_jdapistd_output_pass_setup
ijg_jdapistd_LBB0_18:
        push 1
        pop rax
ijg_jdapistd_LBB0_19:
        add rsp, 8
        pop rbx
        pop rbp
        ret
ijg_jdapistd_output_pass_setup:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[rdi + 36], 204
        je ijg_jdapistd_LBB1_2
        mov rax, qword[rbx + 576]
        mov rdi, rbx
        call qword[rax]
        and dword[rbx + 168], 0
        mov dword[rbx + 36], 204
        jmp ijg_jdapistd_LBB1_2
ijg_jdapistd_LBB1_3:
        mov rax, qword[rbx]
        mov dword[rax + 40], 49
        mov rdi, rbx
        call qword[rax]
ijg_jdapistd_LBB1_2:
        mov rax, qword[rbx + 576]
        cmp dword[rax + 16], 0
        jne ijg_jdapistd_LBB1_3
        cmp dword[rbx + 92], 1
        mov eax, 206
        sbb eax, 0
        mov dword[rbx + 36], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
jpeg_read_scanlines:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r14d, edx
        mov r15, rsi
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        cmp eax, 205
        je ijg_jdapistd_LBB2_2
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdapistd_LBB2_2:
        mov eax, dword[rbx + 140]
        mov ecx, dword[rbx + 168]
        cmp ecx, eax
        jae ijg_jdapistd_LBB2_3
        mov rdx, qword[rbx + 16]
        test rdx, rdx
        je ijg_jdapistd_LBB2_6
        mov qword[rdx + 8], rcx
        mov qword[rdx + 16], rax
        mov rdi, rbx
        call qword[rdx]
ijg_jdapistd_LBB2_6:
        lea r12, [rbp - 36]
        and dword[r12], 0
        mov rax, qword[rbx + 584]
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        mov ecx, r14d
        call qword[rax + 8]
        mov eax, dword[r12]
        add dword[rbx + 168], eax
        jmp ijg_jdapistd_LBB2_7
ijg_jdapistd_LBB2_3:
        mov rax, qword[rbx]
        mov dword[rax + 40], 126
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
        xor eax, eax
ijg_jdapistd_LBB2_7:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
jpeg_read_raw_data:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, edx
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        cmp eax, 206
        je ijg_jdapistd_LBB3_2
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdapistd_LBB3_2:
        mov eax, dword[rbx + 140]
        mov ecx, dword[rbx + 168]
        cmp ecx, eax
        jae ijg_jdapistd_LBB3_3
        mov rdx, qword[rbx + 16]
        test rdx, rdx
        je ijg_jdapistd_LBB3_6
        mov qword[rdx + 8], rcx
        mov qword[rdx + 16], rax
        mov rdi, rbx
        call qword[rdx]
ijg_jdapistd_LBB3_6:
        mov r12d, dword[rbx + 428]
        imul r12d, dword[rbx + 420]
        cmp r15d, r12d
        jae ijg_jdapistd_LBB3_8
        mov rax, qword[rbx]
        mov dword[rax + 40], 24
        mov rdi, rbx
        call qword[rax]
ijg_jdapistd_LBB3_8:
        mov rax, qword[rbx + 592]
        mov rdi, rbx
        mov rsi, r14
        call qword[rax + 24]
        test eax, eax
        je ijg_jdapistd_LBB3_9
        add dword[rbx + 168], r12d
        jmp ijg_jdapistd_LBB3_11
ijg_jdapistd_LBB3_3:
        mov rax, qword[rbx]
        mov dword[rax + 40], 126
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
ijg_jdapistd_LBB3_9:
        xor r12d, r12d
ijg_jdapistd_LBB3_11:
        mov eax, r12d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
jpeg_start_output:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        cmp eax, 204
        je ijg_jdapistd_LBB4_3
        cmp eax, 207
        je ijg_jdapistd_LBB4_3
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdapistd_LBB4_3:
        cmp r14d, 2
        push 1
        pop rax
        cmovge eax, r14d
        mov rcx, qword[rbx + 608]
        cmp dword[rcx + 36], 0
        je ijg_jdapistd_LBB4_5
        mov ecx, dword[rbx + 172]
        cmp eax, ecx
        cmovge eax, ecx
ijg_jdapistd_LBB4_5:
        mov dword[rbx + 180], eax
        mov rdi, rbx
        call ijg_jdapistd_output_pass_setup
        push 1
        pop rax
        pop rbx
        pop r14
        pop rbp
        ret
jpeg_finish_output:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        lea ecx, [rax - 205]
        cmp ecx, 1
        ja ijg_jdapistd_LBB5_3
        cmp dword[rbx + 88], 0
        je ijg_jdapistd_LBB5_4
        mov rax, qword[rbx + 576]
        mov rdi, rbx
        call qword[rax + 8]
        mov dword[rbx + 36], 208
        jmp ijg_jdapistd_LBB5_5
ijg_jdapistd_LBB5_3:
        cmp eax, 208
        je ijg_jdapistd_LBB5_5
ijg_jdapistd_LBB5_4:
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdapistd_LBB5_5:
        mov eax, dword[rbx + 172]
        cmp eax, dword[rbx + 180]
        jg ijg_jdapistd_LBB5_9
        mov rax, qword[rbx + 608]
        cmp dword[rax + 36], 0
        jne ijg_jdapistd_LBB5_9
        mov rdi, rbx
        call qword[rax]
        test eax, eax
        jne ijg_jdapistd_LBB5_5
        xor eax, eax
        jmp ijg_jdapistd_LBB5_10
ijg_jdapistd_LBB5_9:
        mov dword[rbx + 36], 207
        push 1
        pop rax
ijg_jdapistd_LBB5_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_arith_decoder:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop rsi
        mov edx, 344
        call qword[rax]
        mov qword[rbx + 624], rax
        lea rcx, [ijg_jdarith_start_pass]
        mov qword[rax], rcx
        lea rcx, [ijg_jdarith_finish_pass]
        mov qword[rax + 16], rcx
        push -128
        pop rcx
ijg_jdarith_LBB0_1:
        test rcx, rcx
        je ijg_jdarith_LBB0_3
        and qword[rax + rcx + 208], 0
        and qword[rax + rcx + 336], 0
        add rcx, 8
        jmp ijg_jdarith_LBB0_1
ijg_jdarith_LBB0_3:
        mov byte[rax + 336], 113
        cmp dword[rbx + 316], 0
        je ijg_jdarith_LBB0_10
        mov rax, qword[rbx + 8]
        movsxd rdx, dword[rbx + 56]
        shl rdx, 8
        push 1
        pop rsi
        mov rdi, rbx
        call qword[rax]
        mov qword[rbx + 192], rax
        xor ecx, ecx
ijg_jdarith_LBB0_5:
        cmp ecx, dword[rbx + 56]
        jge ijg_jdarith_LBB0_10
        xor edx, edx
ijg_jdarith_LBB0_7:
        cmp edx, 256
        je ijg_jdarith_LBB0_9
        or dword[rax + rdx], -1
        add rdx, 4
        jmp ijg_jdarith_LBB0_7
ijg_jdarith_LBB0_9:
        inc ecx
        add rax, rdx
        jmp ijg_jdarith_LBB0_5
ijg_jdarith_LBB0_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
ijg_jdarith_start_pass:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov r13, qword[rdi + 624]
        cmp dword[rdi + 316], 0
        mov eax, dword[rdi + 540]
        je ijg_jdarith_LBB1_30
        mov ecx, dword[rbx + 544]
        test eax, eax
        je ijg_jdarith_LBB1_2
        cmp ecx, eax
        jl ijg_jdarith_LBB1_10
        cmp ecx, dword[rbx + 568]
        jg ijg_jdarith_LBB1_10
        cmp dword[rbx + 448], 1
        je ijg_jdarith_LBB1_6
        jmp ijg_jdarith_LBB1_10
ijg_jdarith_LBB1_30:
        test eax, eax
        jne ijg_jdarith_LBB1_35
        cmp dword[rbx + 548], 0
        jne ijg_jdarith_LBB1_35
        cmp dword[rbx + 552], 0
        je ijg_jdarith_LBB1_33
ijg_jdarith_LBB1_35:
        mov rax, qword[rbx]
        mov dword[rax + 40], 125
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
ijg_jdarith_LBB1_36:
        lea rax, [ijg_jdarith_decode_mcu]
        jmp ijg_jdarith_LBB1_37
ijg_jdarith_LBB1_2:
        test ecx, ecx
        jne ijg_jdarith_LBB1_10
ijg_jdarith_LBB1_6:
        mov ecx, dword[rbx + 548]
        test ecx, ecx
        je ijg_jdarith_LBB1_7
        dec ecx
        cmp ecx, dword[rbx + 552]
        je ijg_jdarith_LBB1_9
        jmp ijg_jdarith_LBB1_10
ijg_jdarith_LBB1_7:
        mov ecx, dword[rbx + 552]
ijg_jdarith_LBB1_9:
        cmp ecx, 14
        jl ijg_jdarith_LBB1_11
ijg_jdarith_LBB1_10:
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 17
        mov dword[rcx + 44], eax
        mov eax, dword[rbx + 544]
        mov rcx, qword[rbx]
        mov dword[rcx + 48], eax
        mov eax, dword[rbx + 548]
        mov rcx, qword[rbx]
        mov dword[rcx + 52], eax
        mov eax, dword[rbx + 552]
        mov rcx, qword[rbx]
        mov dword[rcx + 56], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdarith_LBB1_11:
        mov qword[rbp - 48], r13
        xor r15d, r15d
        xor ecx, ecx
ijg_jdarith_LBB1_12:
        movsxd rax, dword[rbx + 448]
        cmp rcx, rax
        jge ijg_jdarith_LBB1_23
        mov rax, qword[rbx + 8*rcx + 456]
        movsxd r13, dword[rax + 4]
        mov r12, r13
        shl r12, 8
        add r12, qword[rbx + 192]
        mov eax, dword[rbx + 540]
        test eax, eax
        mov qword[rbp - 56], rcx
        je ijg_jdarith_LBB1_14
        cmp dword[r12], 0
        jns ijg_jdarith_LBB1_17
        mov rax, qword[rbx]
        mov dword[rax + 40], 118
        mov dword[rax + 44], r13d
        mov rax, qword[rbx]
        and dword[rax + 48], 0
        mov rax, qword[rbx]
        mov rdi, rbx
        push -1
        pop rsi
        call qword[rax + 8]
        mov eax, dword[rbx + 540]
        jmp ijg_jdarith_LBB1_17
ijg_jdarith_LBB1_14:
        xor eax, eax
ijg_jdarith_LBB1_17:
        movsxd r14, eax
ijg_jdarith_LBB1_18:
        movsxd rax, dword[rbx + 544]
        cmp r14, rax
        jg ijg_jdarith_LBB1_22
        mov eax, dword[r12 + 4*r14]
        test eax, eax
        cmovle eax, r15d
        cmp dword[rbx + 548], eax
        je ijg_jdarith_LBB1_21
        mov rax, qword[rbx]
        mov dword[rax + 40], 118
        mov dword[rax + 44], r13d
        mov rax, qword[rbx]
        mov dword[rax + 48], r14d
        mov rax, qword[rbx]
        mov rdi, rbx
        push -1
        pop rsi
        call qword[rax + 8]
ijg_jdarith_LBB1_21:
        mov eax, dword[rbx + 552]
        mov dword[r12 + 4*r14], eax
        inc r14
        jmp ijg_jdarith_LBB1_18
ijg_jdarith_LBB1_22:
        mov rcx, qword[rbp - 56]
        inc rcx
        jmp ijg_jdarith_LBB1_12
ijg_jdarith_LBB1_23:
        cmp dword[rbx + 548], 0
        mov eax, dword[rbx + 540]
        je ijg_jdarith_LBB1_24
        test eax, eax
        mov r13, qword[rbp - 48]
        je ijg_jdarith_LBB1_28
        lea rax, [ijg_jdarith_decode_mcu_AC_refine]
        jmp ijg_jdarith_LBB1_37
ijg_jdarith_LBB1_24:
        test eax, eax
        mov r13, qword[rbp - 48]
        je ijg_jdarith_LBB1_25
        lea rax, [ijg_jdarith_decode_mcu_AC_first]
        jmp ijg_jdarith_LBB1_37
ijg_jdarith_LBB1_28:
        lea rax, [ijg_jdarith_decode_mcu_DC_refine]
        jmp ijg_jdarith_LBB1_37
ijg_jdarith_LBB1_25:
        lea rax, [ijg_jdarith_decode_mcu_DC_first]
ijg_jdarith_LBB1_37:
        mov qword[r13 + 8], rax
        xor r14d, r14d
ijg_jdarith_LBB1_38:
        movsxd rax, dword[rbx + 448]
        cmp r14, rax
        jge ijg_jdarith_LBB1_55
        mov r12, qword[rbx + 8*r14 + 456]
        cmp dword[rbx + 316], 0
        je ijg_jdarith_LBB1_42
        cmp dword[rbx + 540], 0
        jne ijg_jdarith_LBB1_49
        cmp dword[rbx + 548], 0
        jne ijg_jdarith_LBB1_54
ijg_jdarith_LBB1_42:
        movsxd r15, dword[r12 + 20]
        cmp r15, 16
        jb ijg_jdarith_LBB1_44
        mov rax, qword[rbx]
        mov dword[rax + 40], 50
        mov dword[rax + 44], r15d
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdarith_LBB1_44:
        mov rdi, qword[r13 + 8*r15 + 80]
        test rdi, rdi
        jne ijg_jdarith_LBB1_46
        mov rax, qword[rbx + 8]
        mov rdi, rbx
        push 1
        pop rsi
        push 64
        pop rdx
        call qword[rax]
        mov rdi, rax
        mov qword[r13 + 8*r15 + 80], rax
ijg_jdarith_LBB1_46:
        xor esi, esi
        push 64
        pop rdx
        call memset
        and dword[r13 + 4*r14 + 44], 0
        and dword[r13 + 4*r14 + 60], 0
        xor eax, eax
        cmp dword[rbx + 316], eax
        je ijg_jdarith_LBB1_47
        cmp dword[rbx + 540], 0
        jne ijg_jdarith_LBB1_49
        jmp ijg_jdarith_LBB1_54
ijg_jdarith_LBB1_47:
        cmp dword[rbx + 568], 0
        je ijg_jdarith_LBB1_54
ijg_jdarith_LBB1_49:
        movsxd r12, dword[r12 + 24]
        cmp r12, 16
        jb ijg_jdarith_LBB1_51
        mov rax, qword[rbx]
        mov dword[rax + 40], 50
        mov dword[rax + 44], r12d
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdarith_LBB1_51:
        mov rdi, qword[r13 + 8*r12 + 208]
        test rdi, rdi
        jne ijg_jdarith_LBB1_53
        mov rax, qword[rbx + 8]
        mov edx, 256
        mov rdi, rbx
        push 1
        pop rsi
        call qword[rax]
        mov rdi, rax
        mov qword[r13 + 8*r12 + 208], rax
ijg_jdarith_LBB1_53:
        mov edx, 256
        xor esi, esi
        call memset
ijg_jdarith_LBB1_54:
        inc r14
        jmp ijg_jdarith_LBB1_38
ijg_jdarith_LBB1_55:
        xorps xmm0, xmm0
        movups dqword[r13 + 24], xmm0
        mov dword[r13 + 40], -16
        mov eax, dword[rbx + 372]
        mov dword[r13 + 76], eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdarith_LBB1_33:
        mov eax, dword[rbx + 544]
        cmp eax, 63
        jg ijg_jdarith_LBB1_36
        cmp eax, dword[rbx + 568]
        jne ijg_jdarith_LBB1_35
        jmp ijg_jdarith_LBB1_36
ijg_jdarith_finish_pass:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
ijg_jdarith_decode_mcu_DC_first:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 64], rsi
        mov rbx, rdi
        mov r14, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        je ijg_jdarith_LBB3_4
        mov eax, dword[r14 + 76]
        test eax, eax
        jne ijg_jdarith_LBB3_3
        mov rdi, rbx
        call ijg_jdarith_process_restart
        mov eax, dword[r14 + 76]
ijg_jdarith_LBB3_3:
        dec eax
        mov dword[r14 + 76], eax
ijg_jdarith_LBB3_4:
        cmp dword[r14 + 40], -1
        je ijg_jdarith_LBB3_18
        xor ecx, ecx
        mov qword[rbp - 48], r14
ijg_jdarith_LBB3_6:
        movsxd rax, dword[rbx + 496]
        cmp rcx, rax
        jge ijg_jdarith_LBB3_18
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 72], rax
        mov qword[rbp - 80], rcx
        movsxd r15, dword[rbx + 4*rcx + 500]
        mov rax, qword[rbx + 8*r15 + 456]
        movsxd r13, dword[rax + 20]
        movsxd r12, dword[r14 + 4*r15 + 60]
        add r12, qword[r14 + 8*r13 + 80]
        mov rdi, rbx
        mov rsi, r12
        call ijg_jdarith_arith_decode
        test eax, eax
        je ijg_jdarith_LBB3_8
        lea rsi, [r12 + 1]
        mov rdi, rbx
        call ijg_jdarith_arith_decode
        mov qword[rbp - 56], rax
        mov eax, eax
        add r12, rax
        add r12, 2
        mov rdi, rbx
        mov rsi, r12
        call ijg_jdarith_arith_decode
        xor edx, edx
        mov r14d, 0
        test eax, eax
        je ijg_jdarith_LBB3_13
        mov rax, qword[rbp - 48]
        mov r12, qword[rax + 8*r13 + 80]
        add r12, 20
        push 1
        pop rax
        mov r14d, eax
ijg_jdarith_LBB3_11:
        mov rdi, rbx
        mov rsi, r12
        call ijg_jdarith_arith_decode
        test eax, eax
        je ijg_jdarith_LBB3_12
        add r14d, r14d
        cmp r14d, 32768
        je ijg_jdarith_LBB3_17
        inc r12
        jmp ijg_jdarith_LBB3_11
ijg_jdarith_LBB3_8:
        and dword[r14 + 4*r15 + 60], 0
        mov r14d, dword[r14 + 4*r15 + 44]
        jmp ijg_jdarith_LBB3_25
ijg_jdarith_LBB3_12:
        xor edx, edx
ijg_jdarith_LBB3_13:
        mov cl, byte[rbx + r13 + 324]
        push 1
        pop rax
        shl rax, cl
        shr rax, 1
        cmp r14d, eax
        jl ijg_jdarith_LBB3_21
        mov cl, byte[rbx + r13 + 340]
        push 1
        pop rax
        shl rax, cl
        shr rax, 1
        mov rcx, qword[rbp - 56]
        lea edx, [4*rcx]
        cmp r14d, eax
        jle ijg_jdarith_LBB3_20
        add edx, 12
        jmp ijg_jdarith_LBB3_21
ijg_jdarith_LBB3_20:
        add edx, 4
ijg_jdarith_LBB3_21:
        mov rax, qword[rbp - 48]
        mov dword[rax + 4*r15 + 60], edx
        add r12, 14
        mov r13d, r14d
ijg_jdarith_LBB3_22:
        cmp r13d, 2
        jb ijg_jdarith_LBB3_24
        sar r13d, 1
        mov rdi, rbx
        mov rsi, r12
        call ijg_jdarith_arith_decode
        test eax, eax
        cmovne eax, r13d
        or r14d, eax
        jmp ijg_jdarith_LBB3_22
ijg_jdarith_LBB3_24:
        lea eax, [r14 + 1]
        cmp dword[rbp - 56], 0
        not r14d
        cmove r14d, eax
        mov rax, qword[rbp - 48]
        add r14d, dword[rax + 4*r15 + 44]
        mov dword[rax + 4*r15 + 44], r14d
ijg_jdarith_LBB3_25:
        mov cl, byte[rbx + 552]
        shl r14d, cl
        mov rax, qword[rbp - 72]
        mov word[rax], r14w
        mov rcx, qword[rbp - 80]
        inc rcx
        mov r14, qword[rbp - 48]
        jmp ijg_jdarith_LBB3_6
ijg_jdarith_LBB3_17:
        mov rax, qword[rbx]
        mov dword[rax + 40], 117
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
        mov rax, qword[rbp - 48]
        or dword[rax + 40], -1
ijg_jdarith_LBB3_18:
        push 1
        pop rax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdarith_decode_mcu_AC_first:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14, rsi
        mov rbx, rdi
        mov r15, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        je ijg_jdarith_LBB4_4
        mov eax, dword[r15 + 76]
        test eax, eax
        jne ijg_jdarith_LBB4_3
        mov rdi, rbx
        call ijg_jdarith_process_restart
        mov eax, dword[r15 + 76]
ijg_jdarith_LBB4_3:
        dec eax
        mov dword[r15 + 76], eax
ijg_jdarith_LBB4_4:
        mov qword[rbp - 48], rbx
        cmp dword[r15 + 40], -1
        je ijg_jdarith_LBB4_22
        mov rcx, qword[rbp - 48]
        mov r13, qword[rcx + 560]
        mov rax, qword[r14]
        mov qword[rbp - 80], rax
        mov rax, qword[rcx + 456]
        movsxd rax, dword[rax + 24]
        mov qword[rbp - 72], rax
        mov r12d, dword[rcx + 540]
        dec r12d
        lea rax, [r15 + 336]
        mov qword[rbp - 96], rax
        mov qword[rbp - 56], r15
        mov qword[rbp - 88], r13
ijg_jdarith_LBB4_6:
        mov rax, qword[rbp - 72]
        mov rbx, qword[r15 + 8*rax + 208]
        lea eax, [r12 + 2*r12]
        movsxd r14, eax
        lea rsi, [rbx + r14]
        mov rdi, qword[rbp - 48]
        call ijg_jdarith_arith_decode
        test eax, eax
        jne ijg_jdarith_LBB4_22
        lea r15, [rbx + r14]
        add r15, 2
        lea eax, [r12 + 1]
        cdqe
        lea r14, [4*rax]
        add r14, r13
        mov rbx, qword[rbp - 48]
ijg_jdarith_LBB4_8:
        lea rsi, [r15 - 1]
        mov rdi, rbx
        call ijg_jdarith_arith_decode
        test eax, eax
        jne ijg_jdarith_LBB4_11
        inc r12d
        add r15, 3
        add r14, 4
        cmp r12d, dword[rbx + 544]
        jl ijg_jdarith_LBB4_8
        jmp ijg_jdarith_LBB4_10
ijg_jdarith_LBB4_11:
        mov rdi, rbx
        mov rsi, qword[rbp - 96]
        call ijg_jdarith_arith_decode
        mov dword[rbp - 60], eax
        mov rdi, rbx
        mov rsi, r15
        call ijg_jdarith_arith_decode
        test eax, eax
        je ijg_jdarith_LBB4_12
        mov rdi, rbx
        mov rsi, r15
        call ijg_jdarith_arith_decode
        push 1
        pop rcx
        mov r13d, ecx
        test eax, eax
        je ijg_jdarith_LBB4_13
        mov rcx, qword[rbp - 72]
        movzx eax, byte[rbx + rcx + 356]
        cmp r12d, eax
        mov r15d, 217
        mov eax, 189
        cmovl r15, rax
        mov rax, qword[rbp - 56]
        add r15, qword[rax + 8*rcx + 208]
        push 2
        pop rax
        mov r13d, eax
ijg_jdarith_LBB4_18:
        mov rdi, rbx
        mov rsi, r15
        call ijg_jdarith_arith_decode
        test eax, eax
        je ijg_jdarith_LBB4_13
        add r13d, r13d
        cmp r13d, 32768
        je ijg_jdarith_LBB4_10
        inc r15
        jmp ijg_jdarith_LBB4_18
ijg_jdarith_LBB4_12:
        xor r13d, r13d
ijg_jdarith_LBB4_13:
        inc r12d
        add r15, 14
        mov ebx, r13d
ijg_jdarith_LBB4_14:
        cmp ebx, 2
        jb ijg_jdarith_LBB4_21
        sar ebx, 1
        mov rdi, qword[rbp - 48]
        mov rsi, r15
        call ijg_jdarith_arith_decode
        test eax, eax
        cmovne eax, ebx
        or r13d, eax
        jmp ijg_jdarith_LBB4_14
ijg_jdarith_LBB4_21:
        lea eax, [r13 + 1]
        cmp dword[rbp - 60], 0
        not r13d
        cmove r13d, eax
        mov rdx, qword[rbp - 48]
        mov cl, byte[rdx + 552]
        shl r13d, cl
        movsxd rax, dword[r14]
        mov rcx, qword[rbp - 80]
        mov word[rcx + 2*rax], r13w
        cmp r12d, dword[rdx + 544]
        mov r15, qword[rbp - 56]
        mov r13, qword[rbp - 88]
        jl ijg_jdarith_LBB4_6
        jmp ijg_jdarith_LBB4_22
ijg_jdarith_LBB4_10:
        mov rax, qword[rbx]
        mov dword[rax + 40], 117
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
        mov rax, qword[rbp - 56]
        or dword[rax + 40], -1
ijg_jdarith_LBB4_22:
        push 1
        pop rax
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdarith_decode_mcu_DC_refine:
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
        mov r15, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        je ijg_jdarith_LBB5_4
        mov eax, dword[r15 + 76]
        test eax, eax
        jne ijg_jdarith_LBB5_3
        mov rdi, r14
        call ijg_jdarith_process_restart
        mov eax, dword[r15 + 76]
ijg_jdarith_LBB5_3:
        dec eax
        mov dword[r15 + 76], eax
ijg_jdarith_LBB5_4:
        add r15, 336
        mov cl, byte[r14 + 552]
        push 1
        pop r12
        shl r12d, cl
        xor r13d, r13d
ijg_jdarith_LBB5_5:
        movsxd rax, dword[r14 + 496]
        cmp r13, rax
        jge ijg_jdarith_LBB5_9
        mov rdi, r14
        mov rsi, r15
        call ijg_jdarith_arith_decode
        test eax, eax
        je ijg_jdarith_LBB5_8
        mov rax, qword[rbx + 8*r13]
        or word[rax], r12w
ijg_jdarith_LBB5_8:
        inc r13
        jmp ijg_jdarith_LBB5_5
ijg_jdarith_LBB5_9:
        push 1
        pop rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdarith_decode_mcu_AC_refine:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14, rsi
        mov r12, rdi
        mov rdx, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        mov qword[rbp - 64], rdx
        mov qword[rbp - 56], rdi
        je ijg_jdarith_LBB6_4
        mov eax, dword[rdx + 76]
        test eax, eax
        jne ijg_jdarith_LBB6_3
        mov rdi, qword[rbp - 56]
        call ijg_jdarith_process_restart
        mov r12, qword[rbp - 56]
        mov rdx, qword[rbp - 64]
        mov eax, dword[rdx + 76]
ijg_jdarith_LBB6_3:
        dec eax
        mov dword[rdx + 76], eax
ijg_jdarith_LBB6_4:
        cmp dword[rdx + 40], -1
        je ijg_jdarith_LBB6_24
        mov rax, qword[r12 + 560]
        mov qword[rbp - 88], rax
        mov rax, qword[r14]
        mov qword[rbp - 72], rax
        mov rax, qword[r12 + 456]
        mov cl, byte[r12 + 552]
        push 1
        pop rsi
        shl esi, cl
        movsxd rax, dword[rax + 24]
        mov qword[rbp - 112], rax
        mov dword[rbp - 44], esi
        neg esi
        mov dword[rbp - 76], esi
        movsxd r14, dword[r12 + 544]
        mov rcx, qword[rbp - 72]
ijg_jdarith_LBB6_6:
        mov rax, qword[rbp - 88]
        movsxd rax, dword[rax + 4*r14]
        cmp word[rcx + 2*rax], 0
        jne ijg_jdarith_LBB6_9
        dec r14
        jne ijg_jdarith_LBB6_6
        xor r14d, r14d
ijg_jdarith_LBB6_9:
        mov r13d, dword[r12 + 540]
        dec r13d
        lea rax, [rdx + 336]
        mov qword[rbp - 96], rax
        mov qword[rbp - 104], r14
ijg_jdarith_LBB6_10:
        mov rax, qword[rbp - 112]
        mov rbx, qword[rdx + 8*rax + 208]
        lea eax, [r13 + 2*r13]
        movsxd r15, eax
        cmp r13d, r14d
        jl ijg_jdarith_LBB6_12
        lea rsi, [rbx + r15]
        mov rdi, qword[rbp - 56]
        call ijg_jdarith_arith_decode
        mov r12, qword[rbp - 56]
        test eax, eax
        jne ijg_jdarith_LBB6_24
ijg_jdarith_LBB6_12:
        movsxd r14, r13d
        inc r13d
        add r15, rbx
        add r15, 2
ijg_jdarith_LBB6_13:
        mov rax, qword[rbp - 88]
        movsxd rbx, dword[rax + 4*r14 + 4]
        mov rax, qword[rbp - 72]
        cmp word[rax + 2*rbx], 0
        jne ijg_jdarith_LBB6_14
        lea rsi, [r15 - 1]
        mov rdi, r12
        call ijg_jdarith_arith_decode
        test eax, eax
        jne ijg_jdarith_LBB6_18
        inc r14
        movsxd rax, dword[r12 + 544]
        inc r13d
        add r15, 3
        cmp r14, rax
        jl ijg_jdarith_LBB6_13
        jmp ijg_jdarith_LBB6_20
ijg_jdarith_LBB6_14:
        mov rdi, qword[rbp - 56]
        mov rsi, r15
        call ijg_jdarith_arith_decode
        mov r12, qword[rbp - 56]
        test eax, eax
        mov rdx, qword[rbp - 64]
        je ijg_jdarith_LBB6_23
        mov rax, qword[rbp - 72]
        lea r14, [rax + 2*rbx]
        movzx eax, word[r14]
        test ax, ax
        js ijg_jdarith_LBB6_16
        add eax, dword[rbp - 44]
        jmp ijg_jdarith_LBB6_22
ijg_jdarith_LBB6_18:
        mov rax, qword[rbp - 72]
        lea r14, [rax + 2*rbx]
        mov rdi, r12
        mov rsi, qword[rbp - 96]
        call ijg_jdarith_arith_decode
        test eax, eax
        mov eax, dword[rbp - 76]
        cmove eax, dword[rbp - 44]
        mov rdx, qword[rbp - 64]
ijg_jdarith_LBB6_22:
        mov word[r14], ax
ijg_jdarith_LBB6_23:
        cmp dword[r12 + 544], r13d
        mov r14, qword[rbp - 104]
        jg ijg_jdarith_LBB6_10
        jmp ijg_jdarith_LBB6_24
ijg_jdarith_LBB6_16:
        sub eax, dword[rbp - 44]
        jmp ijg_jdarith_LBB6_22
ijg_jdarith_LBB6_20:
        mov rax, qword[r12]
        mov dword[rax + 40], 117
        push -1
        pop rsi
        mov rdi, r12
        call qword[rax + 8]
        mov rax, qword[rbp - 64]
        or dword[rax + 40], -1
ijg_jdarith_LBB6_24:
        push 1
        pop rax
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdarith_decode_mcu:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14, rsi
        mov r15, rdi
        mov rbx, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        je ijg_jdarith_LBB7_4
        mov eax, dword[rbx + 76]
        test eax, eax
        jne ijg_jdarith_LBB7_3
        mov rdi, r15
        call ijg_jdarith_process_restart
        mov eax, dword[rbx + 76]
ijg_jdarith_LBB7_3:
        dec eax
        mov dword[rbx + 76], eax
ijg_jdarith_LBB7_4:
        cmp dword[rbx + 40], -1
        je ijg_jdarith_LBB7_30
        mov rax, qword[r15 + 560]
        mov qword[rbp - 112], rax
        lea rax, [rbx + 336]
        mov qword[rbp - 96], rax
        xor ecx, ecx
        mov qword[rbp - 72], rbx
        mov qword[rbp - 48], r15
        mov qword[rbp - 88], r14
ijg_jdarith_LBB7_6:
        movsxd rax, dword[r15 + 496]
        cmp rcx, rax
        jge ijg_jdarith_LBB7_30
        mov rax, qword[r14 + 8*rcx]
        mov qword[rbp - 80], rax
        mov qword[rbp - 104], rcx
        movsxd r12, dword[r15 + 4*rcx + 500]
        mov rax, qword[r15 + 8*r12 + 456]
        mov r14, r15
        mov qword[rbp - 64], rax
        movsxd r15, dword[rax + 20]
        movsxd r13, dword[rbx + 4*r12 + 60]
        add r13, qword[rbx + 8*r15 + 80]
        mov rdi, r14
        mov rsi, r13
        call ijg_jdarith_arith_decode
        test eax, eax
        je ijg_jdarith_LBB7_8
        lea rsi, [r13 + 1]
        mov rdi, r14
        call ijg_jdarith_arith_decode
        mov qword[rbp - 56], rax
        mov eax, eax
        add r13, rax
        add r13, 2
        mov rdi, r14
        mov rsi, r13
        call ijg_jdarith_arith_decode
        xor edx, edx
        mov r14d, 0
        test eax, eax
        je ijg_jdarith_LBB7_13
        mov r13, qword[rbx + 8*r15 + 80]
        add r13, 20
        push 1
        pop rax
        mov r14d, eax
ijg_jdarith_LBB7_11:
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        call ijg_jdarith_arith_decode
        test eax, eax
        je ijg_jdarith_LBB7_12
        add r14d, r14d
        cmp r14d, 32768
        je ijg_jdarith_LBB7_29
        inc r13
        jmp ijg_jdarith_LBB7_11
ijg_jdarith_LBB7_8:
        and dword[rbx + 4*r12 + 60], 0
        mov r14d, dword[rbx + 4*r12 + 44]
        jmp ijg_jdarith_LBB7_23
ijg_jdarith_LBB7_12:
        xor edx, edx
ijg_jdarith_LBB7_13:
        mov rax, qword[rbp - 48]
        mov cl, byte[rax + r15 + 324]
        push 1
        pop rax
        shl rax, cl
        shr rax, 1
        cmp r14d, eax
        jl ijg_jdarith_LBB7_19
        mov rax, qword[rbp - 48]
        mov cl, byte[rax + r15 + 340]
        push 1
        pop rax
        shl rax, cl
        shr rax, 1
        mov rcx, qword[rbp - 56]
        lea edx, [4*rcx]
        cmp r14d, eax
        jle ijg_jdarith_LBB7_18
        add edx, 12
        jmp ijg_jdarith_LBB7_19
ijg_jdarith_LBB7_18:
        add edx, 4
ijg_jdarith_LBB7_19:
        mov dword[rbx + 4*r12 + 60], edx
        add r13, 14
        mov r15d, r14d
ijg_jdarith_LBB7_20:
        cmp r15d, 2
        jb ijg_jdarith_LBB7_22
        sar r15d, 1
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        call ijg_jdarith_arith_decode
        test eax, eax
        cmovne eax, r15d
        or r14d, eax
        jmp ijg_jdarith_LBB7_20
ijg_jdarith_LBB7_22:
        lea eax, [r14 + 1]
        cmp dword[rbp - 56], 0
        not r14d
        cmove r14d, eax
        add r14d, dword[rbx + 4*r12 + 44]
        mov dword[rbx + 4*r12 + 44], r14d
ijg_jdarith_LBB7_23:
        mov rax, qword[rbp - 80]
        mov word[rax], r14w
        mov r15, qword[rbp - 48]
        cmp dword[r15 + 568], 0
        je ijg_jdarith_LBB7_42
        mov rax, qword[rbp - 64]
        movsxd rax, dword[rax + 24]
        mov qword[rbp - 64], rax
        xor r13d, r13d
ijg_jdarith_LBB7_25:
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 64]
        mov rbx, qword[rax + 8*rcx + 208]
        lea eax, [r13 + 2*r13]
        movsxd r14, eax
        lea rsi, [rbx + r14]
        mov rdi, r15
        call ijg_jdarith_arith_decode
        test eax, eax
        jne ijg_jdarith_LBB7_42
        lea r12, [rbx + r14]
        add r12, 2
        lea eax, [r13 + 1]
        cdqe
        mov rcx, qword[rbp - 112]
        lea r14, [rcx + 4*rax]
        mov rbx, qword[rbp - 72]
ijg_jdarith_LBB7_27:
        lea rsi, [r12 - 1]
        mov r15, qword[rbp - 48]
        mov rdi, r15
        call ijg_jdarith_arith_decode
        test eax, eax
        jne ijg_jdarith_LBB7_31
        inc r13d
        add r12, 3
        add r14, 4
        cmp r13d, dword[r15 + 568]
        jl ijg_jdarith_LBB7_27
        jmp ijg_jdarith_LBB7_29
ijg_jdarith_LBB7_31:
        mov rdi, r15
        mov rsi, qword[rbp - 96]
        call ijg_jdarith_arith_decode
        mov dword[rbp - 56], eax
        mov rdi, r15
        mov rsi, r12
        call ijg_jdarith_arith_decode
        test eax, eax
        je ijg_jdarith_LBB7_32
        mov rdi, r15
        mov rsi, r12
        call ijg_jdarith_arith_decode
        push 1
        pop rcx
        mov r15d, ecx
        test eax, eax
        je ijg_jdarith_LBB7_33
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        movzx eax, byte[rax + rcx + 356]
        cmp r13d, eax
        mov r12d, 217
        mov eax, 189
        cmovl r12, rax
        add r12, qword[rbx + 8*rcx + 208]
        push 2
        pop rax
        mov r15d, eax
ijg_jdarith_LBB7_38:
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        call ijg_jdarith_arith_decode
        test eax, eax
        je ijg_jdarith_LBB7_33
        add r15d, r15d
        cmp r15d, 32768
        je ijg_jdarith_LBB7_29
        inc r12
        jmp ijg_jdarith_LBB7_38
ijg_jdarith_LBB7_32:
        xor r15d, r15d
ijg_jdarith_LBB7_33:
        inc r13d
        add r12, 14
        mov ebx, r15d
ijg_jdarith_LBB7_34:
        cmp ebx, 2
        jb ijg_jdarith_LBB7_41
        sar ebx, 1
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        call ijg_jdarith_arith_decode
        test eax, eax
        cmovne eax, ebx
        or r15d, eax
        jmp ijg_jdarith_LBB7_34
ijg_jdarith_LBB7_41:
        lea eax, [r15 + 1]
        cmp dword[rbp - 56], 0
        not r15d
        cmove r15d, eax
        movsxd rax, dword[r14]
        mov rcx, qword[rbp - 80]
        mov word[rcx + 2*rax], r15w
        mov r15, qword[rbp - 48]
        cmp r13d, dword[r15 + 568]
        jl ijg_jdarith_LBB7_25
ijg_jdarith_LBB7_42:
        mov rcx, qword[rbp - 104]
        inc rcx
        mov rbx, qword[rbp - 72]
        mov r14, qword[rbp - 88]
        jmp ijg_jdarith_LBB7_6
ijg_jdarith_LBB7_29:
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 117
        push -1
        pop rsi
        call qword[rax + 8]
        or dword[rbx + 40], -1
ijg_jdarith_LBB7_30:
        push 1
        pop rax
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdarith_process_restart:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 616]
        mov r15, qword[rdi + 624]
        call qword[rax + 16]
        test eax, eax
        jne ijg_jdarith_LBB8_2
        mov rax, qword[rbx]
        mov dword[rax + 40], 25
        mov rdi, rbx
        call qword[rax]
ijg_jdarith_LBB8_2:
        push 64
        pop r14
        xor r13d, r13d
ijg_jdarith_LBB8_3:
        movsxd rax, dword[rbx + 448]
        cmp r13, rax
        jge ijg_jdarith_LBB8_12
        mov r12, qword[rbx + 8*r13 + 456]
        cmp dword[rbx + 316], 0
        je ijg_jdarith_LBB8_7
        cmp dword[rbx + 540], 0
        jne ijg_jdarith_LBB8_10
        cmp dword[rbx + 548], 0
        jne ijg_jdarith_LBB8_11
ijg_jdarith_LBB8_7:
        movsxd rax, dword[r12 + 20]
        mov rdi, qword[r15 + 8*rax + 80]
        xor esi, esi
        mov rdx, r14
        call memset
        and dword[r15 + 4*r13 + 44], 0
        and dword[r15 + 4*r13 + 60], 0
        xor eax, eax
        cmp dword[rbx + 316], eax
        je ijg_jdarith_LBB8_8
        cmp dword[rbx + 540], 0
        je ijg_jdarith_LBB8_11
ijg_jdarith_LBB8_10:
        movsxd rax, dword[r12 + 24]
        mov rdi, qword[r15 + 8*rax + 208]
        mov edx, 256
        xor esi, esi
        call memset
ijg_jdarith_LBB8_11:
        inc r13
        jmp ijg_jdarith_LBB8_3
ijg_jdarith_LBB8_8:
        cmp dword[rbx + 568], 0
        jne ijg_jdarith_LBB8_10
        jmp ijg_jdarith_LBB8_11
ijg_jdarith_LBB8_12:
        xorps xmm0, xmm0
        movups dqword[r15 + 24], xmm0
        mov dword[r15 + 40], -16
        mov eax, dword[rbx + 372]
        mov dword[r15 + 76], eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdarith_arith_decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r15, qword[rdi + 624]
        mov rdx, qword[r15 + 32]
ijg_jdarith_LBB9_1:
        cmp rdx, 32767
        jg ijg_jdarith_LBB9_15
        mov eax, dword[r15 + 40]
        lea ecx, [rax - 1]
        mov dword[r15 + 40], ecx
        test eax, eax
        jg ijg_jdarith_LBB9_14
        cmp dword[r14 + 572], 0
        je ijg_jdarith_LBB9_5
        xor eax, eax
        jmp ijg_jdarith_LBB9_11
ijg_jdarith_LBB9_5:
        mov rdi, r14
        call ijg_jdarith_get_byte
        cmp eax, 255
        jne ijg_jdarith_LBB9_10
ijg_jdarith_LBB9_6:
        mov rdi, r14
        call ijg_jdarith_get_byte
        cmp eax, 255
        je ijg_jdarith_LBB9_6
        test eax, eax
        jne ijg_jdarith_LBB9_8
        mov eax, 255
        jmp ijg_jdarith_LBB9_10
ijg_jdarith_LBB9_8:
        mov dword[r14 + 572], eax
        xor eax, eax
ijg_jdarith_LBB9_10:
        mov ecx, dword[r15 + 40]
        mov eax, eax
ijg_jdarith_LBB9_11:
        mov rdx, qword[r15 + 24]
        shl rdx, 8
        or rdx, rax
        mov qword[r15 + 24], rdx
        lea eax, [rcx + 8]
        mov dword[r15 + 40], eax
        cmp ecx, -9
        jg ijg_jdarith_LBB9_14
        add ecx, 9
        mov dword[r15 + 40], ecx
        jne ijg_jdarith_LBB9_14
        mov qword[r15 + 32], 32768
ijg_jdarith_LBB9_14:
        mov rdx, qword[r15 + 32]
        add rdx, rdx
        mov qword[r15 + 32], rdx
        jmp ijg_jdarith_LBB9_1
ijg_jdarith_LBB9_15:
        movzx eax, byte[rbx]
        mov ecx, eax
        and ecx, 127
        lea rsi, [jpeg_aritab]
        mov rsi, qword[rsi + 8*rcx]
        mov rdi, rsi
        sar rdi, 16
        sub rdx, rdi
        mov qword[r15 + 32], rdx
        mov cl, byte[r15 + 40]
        mov r9, rdx
        shl r9, cl
        mov ecx, esi
        shr ecx, 8
        mov r8, qword[r15 + 24]
        sub r8, r9
        jge ijg_jdarith_LBB9_16
        cmp rdx, 32767
        jg ijg_jdarith_LBB9_21
        mov r8d, eax
        and r8b, -128
        cmp rdx, rdi
        jl ijg_jdarith_LBB9_17
ijg_jdarith_LBB9_20:
        xor r8b, cl
        mov byte[rbx], r8b
        jmp ijg_jdarith_LBB9_21
ijg_jdarith_LBB9_16:
        mov qword[r15 + 24], r8
        mov r8d, eax
        and r8b, -128
        mov qword[r15 + 32], rdi
        cmp rdx, rdi
        jl ijg_jdarith_LBB9_20
ijg_jdarith_LBB9_17:
        xor r8b, sil
        mov byte[rbx], r8b
        xor eax, 128
ijg_jdarith_LBB9_21:
        shr eax, 7
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdarith_get_byte:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, qword[rdi + 40]
        cmp qword[r14 + 8], 0
        jne ijg_jdarith_LBB10_3
        mov rbx, rdi
        call qword[r14 + 24]
        test eax, eax
        jne ijg_jdarith_LBB10_3
        mov rax, qword[rbx]
        mov dword[rax + 40], 25
        mov rdi, rbx
        call qword[rax]
ijg_jdarith_LBB10_3:
        dec qword[r14 + 8]
        mov rax, qword[r14]
        lea rcx, [rax + 1]
        mov qword[r14], rcx
        movzx eax, byte[rax]
        pop rbx
        pop r14
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_d_coef_controller:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15d, esi
        mov r14, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop rsi
        mov edx, 224
        call qword[rax]
        mov rbx, rax
        mov qword[r14 + 592], rax
        lea rax, [ijg_jdcoefct_start_input_pass]
        mov qword[rbx], rax
        lea rax, [ijg_jdcoefct_start_output_pass]
        mov qword[rbx + 16], rax
        and qword[rbx + 216], 0
        test r15d, r15d
        je ijg_jdcoefct_LBB0_5
        mov rax, rbx
        mov rbx, qword[r14 + 304]
        mov qword[rbp - 56], rax
        mov r12, rax
        add r12, 136
        add rbx, 8
        xor r15d, r15d
        lea rax, [ijg_jdcoefct_consume_data]
        mov qword[rbp - 48], rax
        mov qword[rbp - 64], r12
ijg_jdcoefct_LBB0_2:
        movsxd rax, dword[r14 + 56]
        cmp r15, rax
        jge ijg_jdcoefct_LBB0_3
        cmp dword[r14 + 316], 0
        mov eax, dword[rbx + 4]
        lea r12d, [rax + 2*rax]
        cmove r12d, eax
        mov edi, dword[rbx + 20]
        mov rax, qword[r14 + 8]
        mov rax, qword[rax + 40]
        mov qword[rbp - 72], rax
        movsxd rsi, dword[rbx]
        call jround_up
        mov r13, rax
        mov edi, dword[rbx + 24]
        movsxd rsi, dword[rbx + 4]
        call jround_up
        mov rdi, r14
        push 1
        pop rdx
        mov esi, edx
        mov ecx, r13d
        mov r8d, eax
        mov r9d, r12d
        mov r12, qword[rbp - 64]
        call qword[rbp - 72]
        mov qword[r12 + 8*r15], rax
        inc r15
        add rbx, 96
        jmp ijg_jdcoefct_LBB0_2
ijg_jdcoefct_LBB0_3:
        mov rbx, qword[rbp - 56]
        lea r15, [ijg_jdcoefct_decompress_data]
        jmp ijg_jdcoefct_LBB0_11
ijg_jdcoefct_LBB0_5:
        mov rax, qword[r14 + 8]
        push 1
        pop rsi
        mov edx, 1280
        mov rdi, r14
        call qword[rax + 8]
        xor ecx, ecx
        mov rdx, rax
ijg_jdcoefct_LBB0_6:
        cmp rcx, 10
        je ijg_jdcoefct_LBB0_8
        mov qword[rbx + 8*rcx + 56], rdx
        inc rcx
        sub rdx, -128
        jmp ijg_jdcoefct_LBB0_6
ijg_jdcoefct_LBB0_8:
        lea r15, [ijg_jdcoefct_decompress_onepass]
        lea rcx, [ijg_jdcoefct_dummy_consume_data]
        mov qword[rbp - 48], rcx
        cmp dword[r14 + 568], 0
        je ijg_jdcoefct_LBB0_10
        xor r12d, r12d
        jmp ijg_jdcoefct_LBB0_11
ijg_jdcoefct_LBB0_10:
        xor r12d, r12d
        mov edx, 1280
        mov rdi, rax
        xor esi, esi
        call memset
ijg_jdcoefct_LBB0_11:
        mov rax, qword[rbp - 48]
        mov qword[rbx + 8], rax
        mov qword[rbx + 24], r15
        mov qword[rbx + 32], r12
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcoefct_start_input_pass:
        push rbp
        mov rbp, rsp
        and dword[rdi + 176], 0
        pop rbp
        jmp ijg_jdcoefct_start_iMCU_row
ijg_jdcoefct_start_output_pass:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r14, qword[rdi + 592]
        cmp qword[r14 + 32], 0
        je ijg_jdcoefct_LBB2_24
        cmp dword[rbx + 104], 0
        je ijg_jdcoefct_LBB2_22
        cmp dword[rbx + 316], 0
        je ijg_jdcoefct_LBB2_22
        cmp qword[rbx + 192], 0
        je ijg_jdcoefct_LBB2_22
        mov rax, qword[r14 + 216]
        test rax, rax
        jne ijg_jdcoefct_LBB2_6
        mov rax, qword[rbx + 8]
        movsxd rcx, dword[rbx + 56]
        imul rdx, rcx, 24
        push 1
        pop rsi
        mov rdi, rbx
        call qword[rax]
        mov qword[r14 + 216], rax
ijg_jdcoefct_LBB2_6:
        mov rcx, qword[rbx + 304]
        xor edx, edx
        push 1
        pop rsi
        push 1
        pop rdi
        xor r8d, r8d
        xor r9d, r9d
ijg_jdcoefct_LBB2_7:
        movsxd r10, dword[rbx + 56]
        cmp r8, r10
        jge ijg_jdcoefct_LBB2_20
        mov r10, qword[rcx + 80]
        test r10, r10
        je ijg_jdcoefct_LBB2_22
        cmp word[r10], 0
        je ijg_jdcoefct_LBB2_22
        cmp word[r10 + 2], 0
        je ijg_jdcoefct_LBB2_22
        cmp word[r10 + 16], 0
        je ijg_jdcoefct_LBB2_22
        cmp word[r10 + 32], 0
        je ijg_jdcoefct_LBB2_22
        cmp word[r10 + 18], 0
        je ijg_jdcoefct_LBB2_22
        cmp word[r10 + 4], 0
        je ijg_jdcoefct_LBB2_22
        mov r10, qword[rbx + 192]
        mov r11, r8
        shl r11, 8
        cmp dword[r10 + r11], 0
        js ijg_jdcoefct_LBB2_22
        add r10, rdx
        mov r11, rsi
ijg_jdcoefct_LBB2_17:
        cmp r11, 6
        je ijg_jdcoefct_LBB2_19
        mov r15d, dword[r10 + 4*r11]
        mov dword[rax + 4*r11], r15d
        test r15d, r15d
        cmovne r9d, edi
        inc r11
        jmp ijg_jdcoefct_LBB2_17
ijg_jdcoefct_LBB2_19:
        add rax, 24
        inc r8
        add rcx, 96
        add rdx, 256
        jmp ijg_jdcoefct_LBB2_7
ijg_jdcoefct_LBB2_20:
        test r9d, r9d
        je ijg_jdcoefct_LBB2_22
        lea rax, [ijg_jdcoefct_decompress_smooth_data]
        jmp ijg_jdcoefct_LBB2_23
ijg_jdcoefct_LBB2_22:
        lea rax, [ijg_jdcoefct_decompress_data]
ijg_jdcoefct_LBB2_23:
        mov qword[r14 + 24], rax
ijg_jdcoefct_LBB2_24:
        and dword[rbx + 184], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcoefct_consume_data:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, qword[rdi + 592]
        xor r15d, r15d
        push 1
        pop r14
        mov qword[rbp - 48], rdi
ijg_jdcoefct_LBB3_1:
        movsxd rax, dword[rdi + 448]
        cmp r15, rax
        jge ijg_jdcoefct_LBB3_3
        mov rax, qword[rdi + 8*r15 + 456]
        mov r9, qword[rdi + 8]
        movsxd rcx, dword[rax + 4]
        mov rsi, qword[rbx + 8*rcx + 136]
        mov ecx, dword[rax + 12]
        mov edx, dword[rdi + 176]
        imul edx, ecx
        mov rdi, qword[rbp - 48]
        mov r8d, r14d
        call qword[r9 + 64]
        mov rdi, qword[rbp - 48]
        mov qword[rbp + 8*r15 - 96], rax
        inc r15
        jmp ijg_jdcoefct_LBB3_1
ijg_jdcoefct_LBB3_3:
        movsxd r12, dword[rbx + 44]
        lea r14, [rbx + 56]
        mov qword[rbp - 56], rbx
ijg_jdcoefct_LBB3_4:
        movsxd rax, dword[rbx + 48]
        cmp r12, rax
        jge ijg_jdcoefct_LBB3_21
        mov r15d, dword[rbx + 40]
ijg_jdcoefct_LBB3_6:
        cmp r15d, dword[rdi + 488]
        jae ijg_jdcoefct_LBB3_18
        mov eax, dword[rdi + 448]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        xor edx, edx
ijg_jdcoefct_LBB3_8:
        cmp rcx, rax
        je ijg_jdcoefct_LBB3_16
        mov r8, qword[rdi + 8*rcx + 456]
        mov esi, dword[r8 + 56]
        mov edi, esi
        imul edi, r15d
        test esi, esi
        mov r9d, 0
        cmovle esi, r9d
        mov r8d, dword[r8 + 60]
        test r8d, r8d
        cmovle r8d, r9d
        lea r9d, [rdx + rsi]
        shl rdi, 7
        xor r10d, r10d
ijg_jdcoefct_LBB3_10:
        cmp r10, r8
        je ijg_jdcoefct_LBB3_15
        movsxd r11, r9d
        lea rbx, [8*r10]
        add rbx, qword[rbp + 8*rcx - 96]
        mov rbx, qword[rbx + 8*r12]
        add rbx, rdi
        movsxd r13, edx
        lea edx, [rsi + r13]
ijg_jdcoefct_LBB3_12:
        cmp r11, r13
        je ijg_jdcoefct_LBB3_14
        mov qword[r14 + 8*r13], rbx
        inc r13
        sub rbx, -128
        jmp ijg_jdcoefct_LBB3_12
ijg_jdcoefct_LBB3_14:
        inc r10
        add r9d, esi
        jmp ijg_jdcoefct_LBB3_10
ijg_jdcoefct_LBB3_15:
        inc rcx
        mov rdi, qword[rbp - 48]
        jmp ijg_jdcoefct_LBB3_8
ijg_jdcoefct_LBB3_16:
        mov rax, qword[rdi + 624]
        mov rsi, r14
        call qword[rax + 8]
        test eax, eax
        je ijg_jdcoefct_LBB3_19
        inc r15d
        mov rdi, qword[rbp - 48]
        jmp ijg_jdcoefct_LBB3_6
ijg_jdcoefct_LBB3_18:
        mov rbx, qword[rbp - 56]
        and dword[rbx + 40], 0
        inc r12
        jmp ijg_jdcoefct_LBB3_4
ijg_jdcoefct_LBB3_19:
        mov rax, qword[rbp - 56]
        mov dword[rax + 44], r12d
        mov dword[rax + 40], r15d
        xor eax, eax
ijg_jdcoefct_LBB3_20:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcoefct_LBB3_21:
        mov eax, dword[rdi + 176]
        inc eax
        mov dword[rdi + 176], eax
        cmp eax, dword[rdi + 432]
        jae ijg_jdcoefct_LBB3_24
        call ijg_jdcoefct_start_iMCU_row
        push 3
        jmp ijg_jdcoefct_LBB3_23
ijg_jdcoefct_LBB3_24:
        mov rax, qword[rdi + 608]
        call qword[rax + 24]
        push 4
ijg_jdcoefct_LBB3_23:
        pop rax
        jmp ijg_jdcoefct_LBB3_20
ijg_jdcoefct_decompress_data:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 80], rsi
        mov rbx, rdi
        mov rax, qword[rdi + 592]
        mov qword[rbp - 72], rax
        mov eax, dword[rdi + 432]
        dec eax
        mov dword[rbp - 52], eax
ijg_jdcoefct_LBB4_1:
        mov eax, dword[rbx + 180]
        cmp dword[rbx + 172], eax
        jl ijg_jdcoefct_LBB4_4
        jne ijg_jdcoefct_LBB4_6
        mov eax, dword[rbx + 176]
        cmp eax, dword[rbx + 184]
        ja ijg_jdcoefct_LBB4_6
ijg_jdcoefct_LBB4_4:
        mov rax, qword[rbx + 608]
        mov rdi, rbx
        call qword[rax]
        test eax, eax
        jne ijg_jdcoefct_LBB4_1
        xor eax, eax
        jmp ijg_jdcoefct_LBB4_20
ijg_jdcoefct_LBB4_6:
        mov r15, qword[rbx + 304]
        xor ecx, ecx
        mov qword[rbp - 48], rbx
ijg_jdcoefct_LBB4_7:
        movsxd rax, dword[rbx + 56]
        cmp rcx, rax
        jge ijg_jdcoefct_LBB4_19
        mov qword[rbp - 64], rcx
        cmp dword[r15 + 52], 0
        je ijg_jdcoefct_LBB4_18
        mov rbx, qword[rbp - 48]
        mov rax, qword[rbx + 8]
        mov rcx, qword[rbp - 72]
        mov r14, qword[rbp - 64]
        mov rsi, qword[rcx + 8*r14 + 136]
        mov ecx, dword[r15 + 12]
        mov edx, dword[rbx + 184]
        imul edx, ecx
        mov rdi, rbx
        xor r8d, r8d
        call qword[rax + 64]
        mov qword[rbp - 96], rax
        mov eax, dword[rbp - 52]
        cmp dword[rbx + 184], eax
        jae ijg_jdcoefct_LBB4_11
        mov edx, dword[r15 + 12]
        jmp ijg_jdcoefct_LBB4_12
ijg_jdcoefct_LBB4_11:
        mov ecx, dword[r15 + 12]
        mov eax, dword[r15 + 32]
        xor edx, edx
        div ecx
        test edx, edx
        cmove edx, ecx
ijg_jdcoefct_LBB4_12:
        mov rax, qword[rbx + 632]
        mov rax, qword[rax + 8*r14 + 8]
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 80]
        mov r14, qword[rax + 8*r14]
        test edx, edx
        mov eax, 0
        cmovle edx, eax
        xor ecx, ecx
        mov qword[rbp - 88], rdx
ijg_jdcoefct_LBB4_13:
        cmp rcx, rdx
        je ijg_jdcoefct_LBB4_18
        mov rax, qword[rbp - 96]
        mov qword[rbp - 104], rcx
        mov r12, qword[rax + 8*rcx]
        xor ebx, ebx
        xor r13d, r13d
ijg_jdcoefct_LBB4_15:
        cmp ebx, dword[r15 + 28]
        jae ijg_jdcoefct_LBB4_17
        mov rdi, qword[rbp - 48]
        mov rsi, r15
        mov rdx, r12
        mov rcx, r14
        mov r8d, r13d
        call qword[rbp - 112]
        sub r12, -128
        add r13d, dword[r15 + 36]
        inc ebx
        jmp ijg_jdcoefct_LBB4_15
ijg_jdcoefct_LBB4_17:
        movsxd rax, dword[r15 + 40]
        lea r14, [r14 + 8*rax]
        mov rcx, qword[rbp - 104]
        inc rcx
        mov rdx, qword[rbp - 88]
        jmp ijg_jdcoefct_LBB4_13
ijg_jdcoefct_LBB4_18:
        mov rcx, qword[rbp - 64]
        inc rcx
        add r15, 96
        mov rbx, qword[rbp - 48]
        jmp ijg_jdcoefct_LBB4_7
ijg_jdcoefct_LBB4_19:
        mov eax, dword[rbx + 184]
        inc eax
        mov dword[rbx + 184], eax
        cmp eax, dword[rbx + 432]
        push 4
        pop rax
        sbb eax, 0
ijg_jdcoefct_LBB4_20:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcoefct_dummy_consume_data:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
ijg_jdcoefct_decompress_onepass:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov qword[rbp - 104], rsi
        mov rsi, rdi
        mov rax, qword[rdi + 592]
        mov ecx, dword[rdi + 432]
        mov edx, dword[rdi + 488]
        dec edx
        mov dword[rbp - 44], edx
        dec ecx
        mov dword[rbp - 76], ecx
        mov ebx, dword[rax + 44]
        lea r14, [rax + 56]
        mov qword[rbp - 56], rdi
        mov qword[rbp - 88], rax
        mov qword[rbp - 120], r14
ijg_jdcoefct_LBB6_1:
        cmp ebx, dword[rax + 48]
        jge ijg_jdcoefct_LBB6_26
        mov r15d, dword[rax + 40]
        mov qword[rbp - 96], rbx
ijg_jdcoefct_LBB6_3:
        cmp r15d, dword[rbp - 44]
        ja ijg_jdcoefct_LBB6_23
        cmp dword[rsi + 568], 0
        je ijg_jdcoefct_LBB6_6
        mov rdi, qword[r14]
        movsxd rdx, dword[rsi + 496]
        shl rdx, 7
        xor esi, esi
        call memset
        mov rsi, qword[rbp - 56]
ijg_jdcoefct_LBB6_6:
        mov rax, qword[rsi + 624]
        mov rdi, rsi
        mov rsi, r14
        call qword[rax + 8]
        test eax, eax
        je ijg_jdcoefct_LBB6_24
        xor ecx, ecx
        xor r8d, r8d
        mov rsi, qword[rbp - 56]
        mov dword[rbp - 68], r15d
ijg_jdcoefct_LBB6_8:
        movsxd rax, dword[rsi + 448]
        cmp rcx, rax
        jge ijg_jdcoefct_LBB6_22
        mov r12, qword[rsi + 8*rcx + 456]
        cmp dword[r12 + 52], 0
        je ijg_jdcoefct_LBB6_20
        mov qword[rbp - 112], rcx
        xor eax, eax
        cmp r15d, dword[rbp - 44]
        setae al
        mov rcx, qword[rsi + 632]
        movsxd rdx, dword[r12 + 4]
        mov rcx, qword[rcx + 8*rdx + 8]
        mov qword[rbp - 136], rcx
        shl eax, 4
        mov r13d, dword[rax + r12 + 56]
        mov eax, dword[r12 + 40]
        mov ecx, eax
        imul ecx, ebx
        movsxd rdi, ecx
        shl rdi, 3
        mov rcx, qword[rbp - 104]
        add rdi, qword[rcx + 8*rdx]
        mov qword[rbp - 64], rdi
        mov ecx, dword[r12 + 68]
        imul ecx, r15d
        mov dword[rbp - 72], ecx
        xor edi, edi
        test r13d, r13d
        cmovle r13d, edi
ijg_jdcoefct_LBB6_11:
        cmp edi, dword[r12 + 60]
        jge ijg_jdcoefct_LBB6_19
        mov ecx, dword[rbp - 76]
        cmp dword[rsi + 176], ecx
        jb ijg_jdcoefct_LBB6_14
        mov rcx, qword[rbp - 96]
        add ecx, edi
        cmp ecx, dword[r12 + 76]
        jge ijg_jdcoefct_LBB6_18
ijg_jdcoefct_LBB6_14:
        mov qword[rbp - 128], rdi
        mov dword[rbp - 80], r8d
        movsxd rax, r8d
        lea r15, [r14 + 8*rax]
        xor ebx, ebx
        mov r14d, dword[rbp - 72]
ijg_jdcoefct_LBB6_15:
        cmp r13, rbx
        je ijg_jdcoefct_LBB6_17
        mov rdx, qword[r15 + 8*rbx]
        mov rdi, rsi
        mov rsi, r12
        mov rcx, qword[rbp - 64]
        mov r8d, r14d
        call qword[rbp - 136]
        mov rsi, qword[rbp - 56]
        add r14d, dword[r12 + 36]
        inc rbx
        jmp ijg_jdcoefct_LBB6_15
ijg_jdcoefct_LBB6_17:
        mov eax, dword[r12 + 40]
        mov r14, qword[rbp - 120]
        mov r8d, dword[rbp - 80]
        mov rdi, qword[rbp - 128]
ijg_jdcoefct_LBB6_18:
        add r8d, dword[r12 + 56]
        movsxd rcx, eax
        mov rdx, qword[rbp - 64]
        lea rdx, [rdx + 8*rcx]
        mov qword[rbp - 64], rdx
        inc edi
        jmp ijg_jdcoefct_LBB6_11
ijg_jdcoefct_LBB6_19:
        mov rbx, qword[rbp - 96]
        mov r15d, dword[rbp - 68]
        mov rcx, qword[rbp - 112]
        jmp ijg_jdcoefct_LBB6_21
ijg_jdcoefct_LBB6_20:
        add r8d, dword[r12 + 64]
ijg_jdcoefct_LBB6_21:
        inc rcx
        jmp ijg_jdcoefct_LBB6_8
ijg_jdcoefct_LBB6_22:
        inc r15d
        mov rax, qword[rbp - 88]
        jmp ijg_jdcoefct_LBB6_3
ijg_jdcoefct_LBB6_23:
        and dword[rax + 40], 0
        inc ebx
        jmp ijg_jdcoefct_LBB6_1
ijg_jdcoefct_LBB6_24:
        mov rax, qword[rbp - 88]
        mov dword[rax + 44], ebx
        mov dword[rax + 40], r15d
        xor eax, eax
ijg_jdcoefct_LBB6_25:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcoefct_LBB6_26:
        inc dword[rsi + 184]
        mov eax, dword[rsi + 176]
        inc eax
        mov dword[rsi + 176], eax
        cmp eax, dword[rsi + 432]
        jae ijg_jdcoefct_LBB6_29
        mov rdi, rsi
        call ijg_jdcoefct_start_iMCU_row
        push 3
        jmp ijg_jdcoefct_LBB6_28
ijg_jdcoefct_LBB6_29:
        mov rax, qword[rsi + 608]
        mov rdi, rsi
        call qword[rax + 24]
        push 4
ijg_jdcoefct_LBB6_28:
        pop rax
        jmp ijg_jdcoefct_LBB6_25
ijg_jdcoefct_start_iMCU_row:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 592]
        cmp dword[rdi + 448], 2
        jl ijg_jdcoefct_LBB7_2
        mov dword[rax + 48], 1
        jmp ijg_jdcoefct_LBB7_6
ijg_jdcoefct_LBB7_2:
        mov edx, dword[rdi + 432]
        dec edx
        mov rcx, qword[rdi + 456]
        cmp dword[rdi + 176], edx
        jae ijg_jdcoefct_LBB7_4
        mov ecx, dword[rcx + 12]
        jmp ijg_jdcoefct_LBB7_5
ijg_jdcoefct_LBB7_4:
        mov ecx, dword[rcx + 76]
ijg_jdcoefct_LBB7_5:
        mov dword[rax + 48], ecx
ijg_jdcoefct_LBB7_6:
        and qword[rax + 40], 0
        pop rbp
        ret
ijg_jdcoefct_decompress_smooth_data:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 408
        mov qword[rbp - 248], rsi
        mov rbx, rdi
        mov r14, qword[rdi + 592]
        mov eax, dword[rdi + 432]
        dec eax
        mov dword[rbp - 60], eax
ijg_jdcoefct_LBB8_1:
        mov ecx, dword[rbx + 172]
        mov edx, dword[rbx + 180]
        cmp ecx, edx
        jg ijg_jdcoefct_LBB8_7
        mov rax, qword[rbx + 608]
        cmp dword[rax + 36], 0
        jne ijg_jdcoefct_LBB8_7
        cmp ecx, edx
        jne ijg_jdcoefct_LBB8_5
        mov ecx, dword[rbx + 184]
        cmp dword[rbx + 540], 1
        adc ecx, 0
        cmp dword[rbx + 176], ecx
        ja ijg_jdcoefct_LBB8_7
ijg_jdcoefct_LBB8_5:
        mov rdi, rbx
        call qword[rax]
        test eax, eax
        jne ijg_jdcoefct_LBB8_1
        xor eax, eax
        jmp ijg_jdcoefct_LBB8_66
ijg_jdcoefct_LBB8_7:
        mov rax, qword[rbx + 304]
        mov qword[rbp - 56], rax
        xor ecx, ecx
        mov qword[rbp - 88], rbx
        mov qword[rbp - 128], r14
ijg_jdcoefct_LBB8_8:
        movsxd rax, dword[rbx + 56]
        cmp rcx, rax
        jge ijg_jdcoefct_LBB8_65
        mov qword[rbp - 136], rcx
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + 52], 0
        je ijg_jdcoefct_LBB8_64
        mov rbx, qword[rbp - 88]
        mov r13d, dword[rbx + 184]
        cmp r13d, dword[rbp - 60]
        jb ijg_jdcoefct_LBB8_11
        mov edi, dword[rdx + 12]
        mov eax, dword[rdx + 32]
        xor edx, edx
        div edi
        mov ecx, edx
        test edx, edx
        cmove ecx, edi
        mov r12d, ecx
        jmp ijg_jdcoefct_LBB8_13
ijg_jdcoefct_LBB8_11:
        mov edi, dword[rdx + 12]
        lea ecx, [rdi + rdi]
        mov r12d, edi
ijg_jdcoefct_LBB8_13:
        mov r14, qword[rbp - 128]
        test r13d, r13d
        mov r15, qword[rbp - 136]
        je ijg_jdcoefct_LBB8_15
        add ecx, edi
        mov rax, qword[rbx + 8]
        mov rsi, qword[r14 + 8*r15 + 136]
        lea edx, [r13 - 1]
        imul edx, edi
        mov rdi, rbx
        xor r8d, r8d
        call qword[rax + 64]
        mov rdx, qword[rbp - 56]
        movsxd rcx, dword[rdx + 12]
        lea rax, [rax + 8*rcx]
        mov qword[rbp - 144], rax
        jmp ijg_jdcoefct_LBB8_16
ijg_jdcoefct_LBB8_15:
        mov rax, qword[rbx + 8]
        mov rsi, qword[r14 + 8*r15 + 136]
        mov rdi, rbx
        xor edx, edx
        xor r8d, r8d
        call qword[rax + 64]
        mov qword[rbp - 144], rax
        mov rdx, qword[rbp - 56]
ijg_jdcoefct_LBB8_16:
        imul rsi, r15, 24
        mov rcx, qword[rdx + 80]
        movzx eax, word[rcx]
        movzx edi, word[rcx + 2]
        movzx r8d, word[rcx + 16]
        movzx r9d, word[rcx + 32]
        movzx r10d, word[rcx + 18]
        movzx r11d, word[rcx + 4]
        mov rcx, qword[rbx + 632]
        mov rcx, qword[rcx + 8*r15 + 8]
        mov qword[rbp - 312], rcx
        mov ecx, edi
        shl ecx, 7
        mov qword[rbp - 184], rcx
        shl edi, 8
        mov qword[rbp - 224], rdi
        mov ecx, r8d
        shl ecx, 7
        mov qword[rbp - 176], rcx
        shl r8d, 8
        mov qword[rbp - 216], r8
        mov ecx, r9d
        shl ecx, 7
        mov qword[rbp - 168], rcx
        shl r9d, 8
        mov qword[rbp - 208], r9
        mov ecx, r10d
        shl ecx, 7
        mov qword[rbp - 160], rcx
        shl r10d, 8
        mov qword[rbp - 200], r10
        mov ecx, r11d
        shl ecx, 7
        mov qword[rbp - 152], rcx
        shl r11d, 8
        mov qword[rbp - 192], r11
        imul rcx, rax, 36
        mov qword[rbp - 240], rcx
        test r12d, r12d
        lea ecx, [r12 - 1]
        mov qword[rbp - 256], rcx
        mov ecx, 0
        cmovle r12d, ecx
        mov qword[rbp - 272], r12
        lea rcx, [rax + 8*rax]
        mov qword[rbp - 232], rcx
        lea rax, [rax + 4*rax]
        mov qword[rbp - 288], rax
        mov rax, qword[r14 + 216]
        mov qword[rbp - 304], rax
        mov rax, qword[rbp - 248]
        mov rax, qword[rax + 8*r15]
        mov qword[rbp - 96], rax
        xor edi, edi
        mov qword[rbp - 264], r13
        mov qword[rbp - 320], rsi
ijg_jdcoefct_LBB8_17:
        cmp rdi, qword[rbp - 272]
        mov rcx, qword[rbp - 144]
        je ijg_jdcoefct_LBB8_64
        mov r8, qword[rcx + 8*rdi]
        mov eax, r13d
        or eax, edi
        mov qword[rbp - 72], r8
        mov qword[rbp - 80], r8
        je ijg_jdcoefct_LBB8_20
        mov rax, qword[rcx + 8*rdi - 8]
        mov qword[rbp - 80], rax
ijg_jdcoefct_LBB8_20:
        cmp r13d, dword[rbp - 60]
        jb ijg_jdcoefct_LBB8_22
        mov rsi, qword[rbp - 72]
        cmp rdi, qword[rbp - 256]
        je ijg_jdcoefct_LBB8_23
ijg_jdcoefct_LBB8_22:
        mov rsi, qword[rcx + 8*rdi + 8]
ijg_jdcoefct_LBB8_23:
        mov qword[rbp - 280], rdi
        mov rax, qword[rbp - 80]
        movsx r11d, word[rax]
        mov rax, qword[rbp - 72]
        movsx r15d, word[rax]
        mov qword[rbp - 296], rsi
        movsx esi, word[rsi]
        mov ebx, dword[rdx + 28]
        dec ebx
        mov qword[rbp - 104], 0
        xor edx, edx
        xor r14d, r14d
        mov r8d, r11d
        mov r13d, r15d
        mov r12d, esi
        mov dword[rbp - 108], ebx
ijg_jdcoefct_LBB8_24:
        cmp r14d, ebx
        ja ijg_jdcoefct_LBB8_63
        mov dword[rbp - 44], esi
        mov dword[rbp - 48], r11d
        mov dword[rbp - 112], edx
        mov rax, qword[rbp - 72]
        mov rdx, qword[rbp - 104]
        lea rdi, [rax + rdx]
        lea rsi, [rbp - 448]
        push 1
        pop rdx
        mov dword[rbp - 64], r8d
        call jcopy_block_row
        mov r9, r13
        mov r11d, dword[rbp - 64]
        mov r10d, r11d
        mov r8d, r9d
        mov r13d, r12d
        mov dword[rbp - 116], r14d
        cmp r14d, ebx
        jae ijg_jdcoefct_LBB8_27
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 104]
        movsx r10d, word[rax + rcx + 128]
        mov rax, qword[rbp - 72]
        movsx r8d, word[rax + rcx + 128]
        mov rax, qword[rbp - 296]
        movsx r13d, word[rax + rcx + 128]
ijg_jdcoefct_LBB8_27:
        mov rsi, qword[rbp - 320]
        mov rdi, qword[rbp - 304]
        mov ecx, dword[rdi + rsi + 4]
        test ecx, ecx
        mov r14d, dword[rbp - 112]
        je ijg_jdcoefct_LBB8_34
        cmp word[rbp - 446], 0
        jne ijg_jdcoefct_LBB8_34
        mov eax, r15d
        sub eax, r8d
        cdqe
        imul rax, qword[rbp - 240]
        test rax, rax
        js ijg_jdcoefct_LBB8_32
        add rax, qword[rbp - 184]
        xor edx, edx
        div qword[rbp - 224]
        test ecx, ecx
        jle ijg_jdcoefct_LBB8_33
        push -1
        pop rdx
        shl edx, cl
        not edx
        cmp eax, edx
        cmovl edx, eax
        mov eax, edx
        jmp ijg_jdcoefct_LBB8_33
ijg_jdcoefct_LBB8_32:
        mov rdx, qword[rbp - 184]
        sub rdx, rax
        mov rax, rdx
        xor edx, edx
        div qword[rbp - 224]
        mov rdx, rax
        push -1
        pop rax
        shl eax, cl
        not eax
        cmp edx, eax
        cmovl eax, edx
        test ecx, ecx
        cmovle eax, edx
        neg eax
ijg_jdcoefct_LBB8_33:
        mov word[rbp - 446], ax
ijg_jdcoefct_LBB8_34:
        mov ecx, dword[rdi + rsi + 8]
        test ecx, ecx
        je ijg_jdcoefct_LBB8_41
        cmp word[rbp - 432], 0
        jne ijg_jdcoefct_LBB8_41
        mov eax, r11d
        sub eax, r12d
        cdqe
        imul rax, qword[rbp - 240]
        test rax, rax
        js ijg_jdcoefct_LBB8_39
        add rax, qword[rbp - 176]
        xor edx, edx
        div qword[rbp - 216]
        test ecx, ecx
        jle ijg_jdcoefct_LBB8_40
        push -1
        pop rdx
        shl edx, cl
        not edx
        cmp eax, edx
        cmovl edx, eax
        mov eax, edx
        jmp ijg_jdcoefct_LBB8_40
ijg_jdcoefct_LBB8_39:
        mov rdx, qword[rbp - 176]
        sub rdx, rax
        mov rax, rdx
        xor edx, edx
        div qword[rbp - 216]
        mov rdx, rax
        push -1
        pop rax
        shl eax, cl
        not eax
        cmp edx, eax
        cmovl eax, edx
        test ecx, ecx
        cmovle eax, edx
        neg eax
ijg_jdcoefct_LBB8_40:
        mov word[rbp - 432], ax
ijg_jdcoefct_LBB8_41:
        mov ecx, dword[rdi + rsi + 12]
        test ecx, ecx
        je ijg_jdcoefct_LBB8_48
        cmp word[rbp - 416], 0
        jne ijg_jdcoefct_LBB8_48
        mov edx, r11d
        sub edx, r9d
        sub edx, r9d
        add edx, r12d
        movsxd rax, edx
        imul rax, qword[rbp - 232]
        test rax, rax
        js ijg_jdcoefct_LBB8_46
        add rax, qword[rbp - 168]
        xor edx, edx
        div qword[rbp - 208]
        test ecx, ecx
        jle ijg_jdcoefct_LBB8_47
        push -1
        pop rdx
        shl edx, cl
        not edx
        cmp eax, edx
        cmovl edx, eax
        mov eax, edx
        jmp ijg_jdcoefct_LBB8_47
ijg_jdcoefct_LBB8_46:
        mov rdx, qword[rbp - 168]
        sub rdx, rax
        mov rax, rdx
        xor edx, edx
        div qword[rbp - 208]
        mov rdx, rax
        push -1
        pop rax
        shl eax, cl
        not eax
        cmp edx, eax
        cmovl eax, edx
        test ecx, ecx
        cmovle eax, edx
        neg eax
ijg_jdcoefct_LBB8_47:
        mov word[rbp - 416], ax
ijg_jdcoefct_LBB8_48:
        mov ecx, dword[rdi + rsi + 16]
        test ecx, ecx
        je ijg_jdcoefct_LBB8_55
        cmp word[rbp - 430], 0
        jne ijg_jdcoefct_LBB8_55
        mov edx, dword[rbp - 44]
        add edx, r10d
        mov eax, dword[rbp - 48]
        sub eax, edx
        add eax, r13d
        cdqe
        imul rax, qword[rbp - 288]
        test rax, rax
        js ijg_jdcoefct_LBB8_53
        add rax, qword[rbp - 160]
        xor edx, edx
        div qword[rbp - 200]
        test ecx, ecx
        jle ijg_jdcoefct_LBB8_54
        push -1
        pop rdx
        shl edx, cl
        not edx
        cmp eax, edx
        cmovl edx, eax
        mov eax, edx
        jmp ijg_jdcoefct_LBB8_54
ijg_jdcoefct_LBB8_53:
        mov rdx, qword[rbp - 160]
        sub rdx, rax
        mov rax, rdx
        xor edx, edx
        div qword[rbp - 200]
        mov rdx, rax
        push -1
        pop rax
        shl eax, cl
        not eax
        cmp edx, eax
        cmovl eax, edx
        test ecx, ecx
        cmovle eax, edx
        neg eax
ijg_jdcoefct_LBB8_54:
        mov word[rbp - 430], ax
ijg_jdcoefct_LBB8_55:
        mov dword[rbp - 44], r13d
        mov dword[rbp - 48], r12d
        mov r13d, r10d
        mov ecx, dword[rdi + rsi + 20]
        test ecx, ecx
        je ijg_jdcoefct_LBB8_62
        cmp word[rbp - 444], 0
        jne ijg_jdcoefct_LBB8_62
        sub r15d, r9d
        sub r15d, r9d
        add r15d, r8d
        movsxd rax, r15d
        imul rax, qword[rbp - 232]
        test rax, rax
        js ijg_jdcoefct_LBB8_60
        add rax, qword[rbp - 152]
        xor edx, edx
        div qword[rbp - 192]
        test ecx, ecx
        jle ijg_jdcoefct_LBB8_61
        push -1
        pop rdx
        shl edx, cl
        not edx
        cmp eax, edx
        cmovl edx, eax
        mov eax, edx
        jmp ijg_jdcoefct_LBB8_61
ijg_jdcoefct_LBB8_60:
        mov rdx, qword[rbp - 152]
        sub rdx, rax
        mov rax, rdx
        xor edx, edx
        div qword[rbp - 192]
        mov rdx, rax
        push -1
        pop rax
        shl eax, cl
        not eax
        cmp edx, eax
        cmovl eax, edx
        test ecx, ecx
        cmovle eax, edx
        neg eax
ijg_jdcoefct_LBB8_61:
        mov word[rbp - 444], ax
ijg_jdcoefct_LBB8_62:
        mov rdi, qword[rbp - 88]
        mov ebx, r8d
        mov r15, qword[rbp - 56]
        mov rsi, r15
        lea rdx, [rbp - 448]
        mov rcx, qword[rbp - 96]
        mov r8d, r14d
        mov r12, r9
        call qword[rbp - 312]
        mov edx, r14d
        add edx, dword[r15 + 36]
        mov r14d, dword[rbp - 116]
        inc r14d
        sub qword[rbp - 104], -128
        mov r11d, dword[rbp - 64]
        mov r8d, r13d
        mov r15d, r12d
        mov r13d, ebx
        mov esi, dword[rbp - 48]
        mov r12d, dword[rbp - 44]
        mov ebx, dword[rbp - 108]
        jmp ijg_jdcoefct_LBB8_24
ijg_jdcoefct_LBB8_63:
        mov rdx, qword[rbp - 56]
        movsxd rax, dword[rdx + 40]
        mov rcx, qword[rbp - 96]
        lea rcx, [rcx + 8*rax]
        mov qword[rbp - 96], rcx
        mov rdi, qword[rbp - 280]
        inc rdi
        mov r13, qword[rbp - 264]
        jmp ijg_jdcoefct_LBB8_17
ijg_jdcoefct_LBB8_64:
        mov rcx, qword[rbp - 136]
        inc rcx
        add rdx, 96
        mov qword[rbp - 56], rdx
        mov rbx, qword[rbp - 88]
        jmp ijg_jdcoefct_LBB8_8
ijg_jdcoefct_LBB8_65:
        mov eax, dword[rbx + 184]
        inc eax
        mov dword[rbx + 184], eax
        cmp eax, dword[rbx + 432]
        push 4
        pop rax
        sbb eax, 0
ijg_jdcoefct_LBB8_66:
        add rsp, 408
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_color_deconverter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop r14
        push 56
        pop rdx
        mov esi, r14d
        call qword[rax]
        mov r15, rax
        mov qword[rbx + 648], rax
        lea rax, [ijg_jdcolor_start_pass_dcolor]
        mov qword[r15], rax
        mov eax, dword[rbx + 60]
        cmp eax, 7
        ja ijg_jdcolor_LBB0_40
        mov ecx, 204
        bt ecx, eax
        jae ijg_jdcolor_LBB0_18
        cmp dword[rbx + 56], 3
        je ijg_jdcolor_LBB0_4
ijg_jdcolor_LBB0_3:
        mov rax, qword[rbx]
        mov dword[rax + 40], 11
        mov rdi, rbx
        call qword[rax]
ijg_jdcolor_LBB0_4:
        cmp dword[rbx + 396], 0
        je ijg_jdcolor_LBB0_7
        mov eax, dword[rbx + 60]
        or eax, 4
        cmp eax, 6
        je ijg_jdcolor_LBB0_7
        mov rax, qword[rbx]
        mov dword[rax + 40], 28
        mov rdi, rbx
        call qword[rax]
ijg_jdcolor_LBB0_7:
        mov eax, dword[rbx + 64]
        cmp eax, 6
        je ijg_jdcolor_LBB0_28
        cmp eax, 2
        je ijg_jdcolor_LBB0_20
        cmp eax, 4
        je ijg_jdcolor_LBB0_25
        cmp eax, 1
        jne ijg_jdcolor_LBB0_34
        mov dword[rbx + 144], 1
        mov eax, dword[rbx + 60]
        cmp eax, 1
        je ijg_jdcolor_LBB0_15
        cmp eax, 2
        je ijg_jdcolor_LBB0_46
        cmp eax, 7
        je ijg_jdcolor_LBB0_15
        cmp eax, 3
        jne ijg_jdcolor_LBB0_33
ijg_jdcolor_LBB0_15:
        lea rax, [ijg_jdcolor_grayscale_convert]
        mov qword[r15 + 8], rax
        movsxd rax, dword[rbx + 56]
        push 1
        pop rcx
        mov edx, 148
ijg_jdcolor_LBB0_16:
        cmp rcx, rax
        jge ijg_jdcolor_LBB0_43
        mov rsi, qword[rbx + 304]
        and dword[rsi + rdx], 0
        inc rcx
        add rdx, 96
        jmp ijg_jdcolor_LBB0_16
ijg_jdcolor_LBB0_18:
        push 48
        pop rcx
        bt ecx, eax
        jae ijg_jdcolor_LBB0_38
        cmp dword[rbx + 56], 4
        jne ijg_jdcolor_LBB0_3
        jmp ijg_jdcolor_LBB0_4
ijg_jdcolor_LBB0_20:
        mov dword[rbx + 144], 3
        mov eax, dword[rbx + 60]
        cmp eax, 7
        je ijg_jdcolor_LBB0_52
        cmp eax, 2
        je ijg_jdcolor_LBB0_30
        cmp eax, 3
        je ijg_jdcolor_LBB0_50
        cmp eax, 1
        jne ijg_jdcolor_LBB0_33
        lea rax, [ijg_jdcolor_gray_rgb_convert]
        jmp ijg_jdcolor_LBB0_42
ijg_jdcolor_LBB0_25:
        mov dword[rbx + 144], 4
        mov eax, dword[rbx + 60]
        cmp eax, 4
        je ijg_jdcolor_LBB0_37
        cmp eax, 5
        jne ijg_jdcolor_LBB0_33
        lea rax, [ijg_jdcolor_ycck_cmyk_convert]
        jmp ijg_jdcolor_LBB0_51
ijg_jdcolor_LBB0_28:
        mov dword[rbx + 144], 3
        cmp dword[rbx + 60], 6
        je ijg_jdcolor_LBB0_30
        mov rax, qword[rbx]
        mov dword[rax + 40], 28
        mov rdi, rbx
        call qword[rax]
ijg_jdcolor_LBB0_30:
        mov eax, dword[rbx + 396]
        cmp eax, 1
        je ijg_jdcolor_LBB0_41
        test eax, eax
        jne ijg_jdcolor_LBB0_33
        lea rax, [ijg_jdcolor_rgb_convert]
        jmp ijg_jdcolor_LBB0_42
ijg_jdcolor_LBB0_33:
        mov rax, qword[rbx]
        mov dword[rax + 40], 28
        mov rdi, rbx
        call qword[rax]
        jmp ijg_jdcolor_LBB0_43
ijg_jdcolor_LBB0_34:
        cmp eax, dword[rbx + 60]
        je ijg_jdcolor_LBB0_36
        mov rax, qword[rbx]
        mov dword[rax + 40], 28
        mov rdi, rbx
        call qword[rax]
ijg_jdcolor_LBB0_36:
        mov eax, dword[rbx + 56]
        mov dword[rbx + 144], eax
ijg_jdcolor_LBB0_37:
        lea rax, [ijg_jdcolor_null_convert]
        jmp ijg_jdcolor_LBB0_42
ijg_jdcolor_LBB0_38:
        cmp eax, 1
        jne ijg_jdcolor_LBB0_40
        cmp dword[rbx + 56], 1
        jne ijg_jdcolor_LBB0_3
        jmp ijg_jdcolor_LBB0_4
ijg_jdcolor_LBB0_40:
        cmp dword[rbx + 56], 0
        jle ijg_jdcolor_LBB0_3
        jmp ijg_jdcolor_LBB0_4
ijg_jdcolor_LBB0_41:
        lea rax, [ijg_jdcolor_rgb1_rgb_convert]
ijg_jdcolor_LBB0_42:
        mov qword[r15 + 8], rax
ijg_jdcolor_LBB0_43:
        cmp dword[rbx + 108], 0
        jne ijg_jdcolor_LBB0_45
        mov r14d, dword[rbx + 144]
ijg_jdcolor_LBB0_45:
        mov dword[rbx + 148], r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcolor_LBB0_46:
        mov eax, dword[rbx + 396]
        cmp eax, 1
        je ijg_jdcolor_LBB0_55
        test eax, eax
        jne ijg_jdcolor_LBB0_56
        lea rax, [ijg_jdcolor_rgb_gray_convert]
        jmp ijg_jdcolor_LBB0_49
ijg_jdcolor_LBB0_50:
        lea rax, [ijg_jdcolor_ycc_rgb_convert]
ijg_jdcolor_LBB0_51:
        mov qword[r15 + 8], rax
        mov rdi, rbx
        call ijg_jdcolor_build_ycc_rgb_table
        jmp ijg_jdcolor_LBB0_43
ijg_jdcolor_LBB0_52:
        lea rax, [ijg_jdcolor_ycc_rgb_convert]
        mov qword[r15 + 8], rax
        mov r12, qword[rbx + 648]
        mov rax, qword[rbx + 8]
        push 1
        pop r15
        mov edx, 1024
        mov rdi, rbx
        mov esi, r15d
        call qword[rax]
        mov qword[r12 + 16], rax
        mov rax, qword[rbx + 8]
        mov edx, 1024
        mov rdi, rbx
        mov esi, r15d
        call qword[rax]
        mov qword[r12 + 24], rax
        mov rax, qword[rbx + 8]
        mov edx, 2048
        mov rdi, rbx
        mov esi, r15d
        call qword[rax]
        mov qword[r12 + 32], rax
        mov rax, qword[rbx + 8]
        mov edx, 2048
        mov rdi, rbx
        mov esi, r15d
        call qword[rax]
        mov qword[r12 + 40], rax
        mov rcx, qword[r12 + 16]
        mov rdx, qword[r12 + 24]
        mov rsi, qword[r12 + 32]
        mov edi, 5806464
        mov r8d, 11981184
        mov r9, -29696512
        mov r10, -23488896
        xor r11d, r11d
ijg_jdcolor_LBB0_53:
        cmp r11, 1024
        je ijg_jdcolor_LBB0_43
        mov r15, r10
        shr r15, 16
        mov dword[rcx + r11], r15d
        mov r15, r9
        shr r15, 16
        mov dword[rdx + r11], r15d
        mov qword[rsi + 2*r11], r8
        mov qword[rax + 2*r11], rdi
        add r11, 4
        add rdi, -45107
        add r8, -93603
        add r9, 232260
        add r10, 183763
        jmp ijg_jdcolor_LBB0_53
ijg_jdcolor_LBB0_55:
        lea rax, [ijg_jdcolor_rgb1_gray_convert]
ijg_jdcolor_LBB0_49:
        mov qword[r15 + 8], rax
        jmp ijg_jdcolor_LBB0_57
ijg_jdcolor_LBB0_56:
        mov rax, qword[rbx]
        mov dword[rax + 40], 28
        mov rdi, rbx
        call qword[rax]
ijg_jdcolor_LBB0_57:
        mov r15, qword[rbx + 648]
        mov rax, qword[rbx + 8]
        push 1
        pop rsi
        mov edx, 6144
        mov rdi, rbx
        call qword[rax]
        mov qword[r15 + 48], rax
        add rax, 4096
        mov ecx, 32768
        xor edx, edx
        xor esi, esi
ijg_jdcolor_LBB0_58:
        cmp rcx, 1945344
        je ijg_jdcolor_LBB0_43
        mov qword[rax - 4096], rdx
        mov qword[rax - 2048], rsi
        mov qword[rax], rcx
        add rcx, 7471
        add rsi, 38470
        add rax, 8
        add rdx, 19595
        jmp ijg_jdcolor_LBB0_58
ijg_jdcolor_start_pass_dcolor:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
ijg_jdcolor_grayscale_convert:
        push rbp
        mov rbp, rsp
        mov rax, qword[rsi]
        mov r9d, dword[rdi + 136]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        xor ecx, ecx
        pop rbp
        jmp jcopy_sample_rows
ijg_jdcolor_rgb_gray_convert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov rax, qword[rdi + 648]
        mov rax, qword[rax + 48]
        mov edi, dword[rdi + 136]
ijg_jdcolor_LBB3_2:
        test r8d, r8d
        jle ijg_jdcolor_LBB3_6
        dec r8d
        mov r11d, edx
        mov r9, qword[rsi]
        mov r10, qword[rsi + 8]
        mov r9, qword[r9 + 8*r11]
        mov r10, qword[r10 + 8*r11]
        mov rbx, qword[rsi + 16]
        mov r11, qword[rbx + 8*r11]
        mov rbx, qword[rcx]
        xor r14d, r14d
ijg_jdcolor_LBB3_4:
        cmp rdi, r14
        je ijg_jdcolor_LBB3_1
        movzx r15d, byte[r9 + r14]
        movzx r12d, byte[r10 + r14]
        movzx r13d, byte[r11 + r14]
        mov r12d, dword[rax + 8*r12 + 2048]
        add r12d, dword[rax + 8*r15]
        add r12d, dword[rax + 8*r13 + 4096]
        shr r12d, 16
        mov byte[rbx + r14], r12b
        inc r14
        jmp ijg_jdcolor_LBB3_4
ijg_jdcolor_LBB3_1:
        inc edx
        add rcx, 8
        jmp ijg_jdcolor_LBB3_2
ijg_jdcolor_LBB3_6:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcolor_rgb1_gray_convert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov rax, qword[rdi + 648]
        mov rax, qword[rax + 48]
        mov edi, dword[rdi + 136]
ijg_jdcolor_LBB4_2:
        test r8d, r8d
        jle ijg_jdcolor_LBB4_6
        dec r8d
        mov r11d, edx
        mov r9, qword[rsi]
        mov r10, qword[rsi + 8]
        mov r9, qword[r9 + 8*r11]
        mov r10, qword[r10 + 8*r11]
        mov rbx, qword[rsi + 16]
        mov r11, qword[rbx + 8*r11]
        mov rbx, qword[rcx]
        xor r14d, r14d
ijg_jdcolor_LBB4_4:
        cmp rdi, r14
        je ijg_jdcolor_LBB4_1
        movzx r15d, byte[r10 + r14]
        mov r12b, byte[r9 + r14]
        add r12b, r15b
        add r12b, -128
        mov r13b, byte[r11 + r14]
        add r13b, r15b
        movzx r12d, r12b
        mov r15d, dword[rax + 8*r15 + 2048]
        add r15d, dword[rax + 8*r12]
        add r13b, -128
        movzx r12d, r13b
        add r15d, dword[rax + 8*r12 + 4096]
        shr r15d, 16
        mov byte[rbx + r14], r15b
        inc r14
        jmp ijg_jdcolor_LBB4_4
ijg_jdcolor_LBB4_1:
        inc edx
        add rcx, 8
        jmp ijg_jdcolor_LBB4_2
ijg_jdcolor_LBB4_6:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcolor_gray_rgb_convert:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 136]
ijg_jdcolor_LBB5_2:
        test r8d, r8d
        jle ijg_jdcolor_LBB5_6
        dec r8d
        mov rdi, qword[rsi]
        mov r9d, edx
        mov rdi, qword[rdi + 8*r9]
        mov r9, qword[rcx]
        add r9, 2
        xor r10d, r10d
ijg_jdcolor_LBB5_4:
        cmp rax, r10
        je ijg_jdcolor_LBB5_1
        mov r11b, byte[rdi + r10]
        mov byte[r9], r11b
        mov byte[r9 - 1], r11b
        mov byte[r9 - 2], r11b
        inc r10
        add r9, 3
        jmp ijg_jdcolor_LBB5_4
ijg_jdcolor_LBB5_1:
        inc edx
        add rcx, 8
        jmp ijg_jdcolor_LBB5_2
ijg_jdcolor_LBB5_6:
        pop rbp
        ret
ijg_jdcolor_ycc_rgb_convert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 32
        mov qword[rbp - 56], rsi
        mov r9, qword[rdi + 648]
        mov eax, dword[rdi + 136]
        mov rdi, qword[rdi + 440]
        mov rsi, qword[r9 + 16]
        mov qword[rbp - 72], rsi
        mov r10, qword[r9 + 24]
        mov r11, qword[r9 + 32]
        mov rbx, qword[r9 + 40]
ijg_jdcolor_LBB6_2:
        test r8d, r8d
        jle ijg_jdcolor_LBB6_6
        dec r8d
        mov dword[rbp - 48], r8d
        mov dword[rbp - 44], edx
        mov r9d, edx
        mov rdx, qword[rbp - 56]
        mov r14, qword[rdx]
        mov r15, qword[rdx + 8]
        mov r14, qword[r14 + 8*r9]
        mov r15, qword[r15 + 8*r9]
        mov r12, qword[rdx + 16]
        mov r12, qword[r12 + 8*r9]
        mov qword[rbp - 64], rcx
        mov r13, qword[rcx]
        xor r9d, r9d
ijg_jdcolor_LBB6_4:
        cmp rax, r9
        je ijg_jdcolor_LBB6_1
        movzx ecx, byte[r14 + r9]
        movzx r8d, byte[r12 + r9]
        mov rdx, qword[rbp - 72]
        movsxd rdx, dword[rdx + 4*r8]
        add rdx, rcx
        mov dl, byte[rdi + rdx]
        movzx esi, byte[r15 + r9]
        mov byte[r13], dl
        mov rdx, qword[r11 + 8*r8]
        add rdx, qword[rbx + 8*rsi]
        shr rdx, 16
        movsxd rdx, edx
        add rdx, rcx
        mov dl, byte[rdi + rdx]
        mov byte[r13 + 1], dl
        movsxd rdx, dword[r10 + 4*rsi]
        add rdx, rcx
        mov cl, byte[rdi + rdx]
        mov byte[r13 + 2], cl
        add r13, 3
        inc r9
        jmp ijg_jdcolor_LBB6_4
ijg_jdcolor_LBB6_1:
        mov edx, dword[rbp - 44]
        inc edx
        mov rcx, qword[rbp - 64]
        add rcx, 8
        mov r8d, dword[rbp - 48]
        jmp ijg_jdcolor_LBB6_2
ijg_jdcolor_LBB6_6:
        add rsp, 32
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcolor_build_ycc_rgb_table:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r15, qword[rdi + 648]
        mov rax, qword[rdi + 8]
        push 1
        pop r14
        mov edx, 1024
        mov esi, r14d
        call qword[rax]
        mov qword[r15 + 16], rax
        mov rax, qword[rbx + 8]
        mov edx, 1024
        mov rdi, rbx
        mov esi, r14d
        call qword[rax]
        mov qword[r15 + 24], rax
        mov rax, qword[rbx + 8]
        mov edx, 2048
        mov rdi, rbx
        mov esi, r14d
        call qword[rax]
        mov qword[r15 + 32], rax
        mov rax, qword[rbx + 8]
        mov edx, 2048
        mov rdi, rbx
        mov esi, r14d
        call qword[rax]
        mov qword[r15 + 40], rax
        mov rcx, qword[r15 + 16]
        mov rdx, qword[r15 + 24]
        mov rsi, qword[r15 + 32]
        mov edi, 2919552
        mov r8d, 5990656
        mov r9, -14831872
        mov r10, -11728000
        xor r11d, r11d
ijg_jdcolor_LBB7_1:
        cmp r11, 1024
        je ijg_jdcolor_LBB7_3
        mov rbx, r10
        shr rbx, 16
        mov dword[rcx + r11], ebx
        mov rbx, r9
        shr rbx, 16
        mov dword[rdx + r11], ebx
        mov qword[rsi + 2*r11], r8
        mov qword[rax + 2*r11], rdi
        add r11, 4
        add rdi, -22553
        add r8, -46802
        add r9, 116130
        add r10, 91881
        jmp ijg_jdcolor_LBB7_1
ijg_jdcolor_LBB7_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcolor_rgb_convert:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, dword[rdi + 136]
ijg_jdcolor_LBB8_2:
        test r8d, r8d
        jle ijg_jdcolor_LBB8_6
        dec r8d
        mov r10d, edx
        mov rdi, qword[rsi]
        mov r9, qword[rsi + 8]
        mov rdi, qword[rdi + 8*r10]
        mov r9, qword[r9 + 8*r10]
        mov r11, qword[rsi + 16]
        mov r10, qword[r11 + 8*r10]
        mov r11, qword[rcx]
        xor ebx, ebx
ijg_jdcolor_LBB8_4:
        cmp rax, rbx
        je ijg_jdcolor_LBB8_1
        mov r14b, byte[rdi + rbx]
        mov byte[r11], r14b
        mov r14b, byte[r9 + rbx]
        mov byte[r11 + 1], r14b
        mov r14b, byte[r10 + rbx]
        mov byte[r11 + 2], r14b
        add r11, 3
        inc rbx
        jmp ijg_jdcolor_LBB8_4
ijg_jdcolor_LBB8_1:
        inc edx
        add rcx, 8
        jmp ijg_jdcolor_LBB8_2
ijg_jdcolor_LBB8_6:
        pop rbx
        pop r14
        pop rbp
        ret
ijg_jdcolor_rgb1_rgb_convert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, dword[rdi + 136]
ijg_jdcolor_LBB9_2:
        test r8d, r8d
        jle ijg_jdcolor_LBB9_6
        dec r8d
        mov r10d, edx
        mov rdi, qword[rsi]
        mov r9, qword[rsi + 8]
        mov rdi, qword[rdi + 8*r10]
        mov r9, qword[r9 + 8*r10]
        mov r11, qword[rsi + 16]
        mov r10, qword[r11 + 8*r10]
        mov r11, qword[rcx]
        xor ebx, ebx
ijg_jdcolor_LBB9_4:
        cmp rax, rbx
        je ijg_jdcolor_LBB9_1
        mov r14b, byte[r9 + rbx]
        mov r15b, byte[rdi + rbx]
        add r15b, r14b
        add r15b, -128
        mov r12b, byte[r10 + rbx]
        add r12b, r14b
        mov byte[r11], r15b
        mov byte[r11 + 1], r14b
        add r12b, -128
        mov byte[r11 + 2], r12b
        add r11, 3
        inc rbx
        jmp ijg_jdcolor_LBB9_4
ijg_jdcolor_LBB9_1:
        inc edx
        add rcx, 8
        jmp ijg_jdcolor_LBB9_2
ijg_jdcolor_LBB9_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcolor_ycck_cmyk_convert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 48
        mov qword[rbp - 56], rcx
        mov qword[rbp - 64], rsi
        mov rcx, qword[rdi + 648]
        mov eax, dword[rdi + 136]
        mov qword[rbp - 88], rax
        mov rdi, qword[rdi + 440]
        mov rax, qword[rcx + 16]
        mov qword[rbp - 80], rax
        mov rax, qword[rcx + 24]
        mov qword[rbp - 72], rax
        mov r11, qword[rcx + 32]
        mov rbx, qword[rcx + 40]
        mov r10, qword[rbp - 80]
ijg_jdcolor_LBB10_2:
        test r8d, r8d
        jle ijg_jdcolor_LBB10_6
        dec r8d
        mov dword[rbp - 48], r8d
        mov dword[rbp - 44], edx
        mov ecx, edx
        mov rax, qword[rbp - 64]
        mov r9, qword[rax]
        mov r15, qword[rax + 8]
        mov r14, qword[r9 + 8*rcx]
        mov r15, qword[r15 + 8*rcx]
        mov r9, qword[rax + 16]
        mov r12, qword[r9 + 8*rcx]
        mov r9, qword[rax + 24]
        mov r13, qword[r9 + 8*rcx]
        mov rax, qword[rbp - 56]
        mov r9, qword[rax]
        xor ecx, ecx
ijg_jdcolor_LBB10_4:
        cmp qword[rbp - 88], rcx
        je ijg_jdcolor_LBB10_1
        movzx eax, byte[r14 + rcx]
        movzx edx, byte[r15 + rcx]
        movzx esi, byte[r12 + rcx]
        xor eax, 255
        mov r8d, eax
        sub r8d, dword[r10 + 4*rsi]
        movsxd r8, r8d
        mov r8b, byte[rdi + r8]
        mov byte[r9 + 4*rcx], r8b
        mov rsi, qword[r11 + 8*rsi]
        add rsi, qword[rbx + 8*rdx]
        shr rsi, 16
        mov r8d, eax
        sub r8d, esi
        movsxd rsi, r8d
        mov sil, byte[rdi + rsi]
        mov byte[r9 + 4*rcx + 1], sil
        mov rsi, qword[rbp - 72]
        sub eax, dword[rsi + 4*rdx]
        cdqe
        mov al, byte[rdi + rax]
        mov byte[r9 + 4*rcx + 2], al
        mov al, byte[r13 + rcx]
        mov byte[r9 + 4*rcx + 3], al
        inc rcx
        jmp ijg_jdcolor_LBB10_4
ijg_jdcolor_LBB10_1:
        mov edx, dword[rbp - 44]
        inc edx
        add qword[rbp - 56], 8
        mov r8d, dword[rbp - 48]
        jmp ijg_jdcolor_LBB10_2
ijg_jdcolor_LBB10_6:
        add rsp, 48
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdcolor_null_convert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        movsxd rax, dword[rdi + 56]
        mov edi, dword[rdi + 136]
        xor r9d, r9d
        test eax, eax
        cmovg r9d, eax
ijg_jdcolor_LBB11_1:
        test r8d, r8d
        jle ijg_jdcolor_LBB11_9
        dec r8d
        mov r10d, edx
        xor r11d, r11d
ijg_jdcolor_LBB11_3:
        cmp r11, r9
        je ijg_jdcolor_LBB11_8
        mov rbx, qword[rsi + 8*r11]
        mov rbx, qword[rbx + 8*r10]
        mov r14, qword[rcx]
        add r14, r11
        xor r15d, r15d
ijg_jdcolor_LBB11_5:
        cmp edi, r15d
        je ijg_jdcolor_LBB11_7
        mov r12b, byte[rbx + r15]
        mov byte[r14], r12b
        add r14, rax
        inc r15
        jmp ijg_jdcolor_LBB11_5
ijg_jdcolor_LBB11_7:
        inc r11
        jmp ijg_jdcolor_LBB11_3
ijg_jdcolor_LBB11_8:
        inc edx
        add rcx, 8
        jmp ijg_jdcolor_LBB11_1
ijg_jdcolor_LBB11_9:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_inverse_dct:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop r14
        mov edx, 128
        mov esi, r14d
        call qword[rax]
        mov r15, rax
        mov qword[rbx + 632], rax
        lea rax, [ijg_jddctmgr_start_pass]
        mov qword[r15], rax
        mov r12, qword[rbx + 304]
        add r12, 88
        xor r13d, r13d
ijg_jddctmgr_LBB0_1:
        movsxd rax, dword[rbx + 56]
        cmp r13, rax
        jge ijg_jddctmgr_LBB0_3
        mov rax, qword[rbx + 8]
        mov edx, 256
        mov rdi, rbx
        mov esi, r14d
        call qword[rax]
        mov qword[r12], rax
        mov edx, 256
        mov rdi, rax
        xor esi, esi
        call memset
        or dword[r15 + 4*r13 + 88], -1
        inc r13
        add r12, 96
        jmp ijg_jddctmgr_LBB0_1
ijg_jddctmgr_LBB0_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jddctmgr_start_pass:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov r14, qword[rdi + 304]
        mov r15, qword[rdi + 632]
        xor r12d, r12d
        xor r13d, r13d
ijg_jddctmgr_LBB1_1:
        movsxd rax, dword[rbx + 56]
        cmp r12, rax
        jge ijg_jddctmgr_LBB1_14
        mov eax, dword[r14 + 36]
        mov ecx, eax
        shl ecx, 8
        add ecx, dword[r14 + 40]
        cmp ecx, 2056
        jne ijg_jddctmgr_LBB1_5
        cmp dword[rbx + 96], 0
        lea rax, [jpeg_idct_islow]
        je ijg_jddctmgr_LBB1_7
        mov rax, qword[rbx]
        mov dword[rax + 40], 49
        jmp ijg_jddctmgr_LBB1_6
ijg_jddctmgr_LBB1_5:
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 7
        mov dword[rcx + 44], eax
        mov eax, dword[r14 + 40]
        mov rcx, qword[rbx]
        mov dword[rcx + 48], eax
        mov rax, qword[rbx]
ijg_jddctmgr_LBB1_6:
        mov rdi, rbx
        call qword[rax]
        mov rax, r13
ijg_jddctmgr_LBB1_7:
        mov r13, rax
        mov qword[r15 + 8*r12 + 8], rax
        cmp dword[r14 + 52], 0
        je ijg_jddctmgr_LBB1_13
        cmp dword[r15 + 4*r12 + 88], 0
        je ijg_jddctmgr_LBB1_13
        mov rax, qword[r14 + 80]
        test rax, rax
        je ijg_jddctmgr_LBB1_13
        and dword[r15 + 4*r12 + 88], 0
        mov rcx, qword[r14 + 88]
        xor edx, edx
ijg_jddctmgr_LBB1_11:
        cmp rdx, 64
        je ijg_jddctmgr_LBB1_13
        movzx esi, word[rax + 2*rdx]
        mov dword[rcx + 4*rdx], esi
        inc rdx
        jmp ijg_jddctmgr_LBB1_11
ijg_jddctmgr_LBB1_13:
        inc r12
        add r14, 96
        jmp ijg_jddctmgr_LBB1_1
ijg_jddctmgr_LBB1_14:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_huff_decoder:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop rsi
        mov edx, 376
        call qword[rax]
        mov rbx, rax
        mov qword[r14 + 624], rax
        lea rax, [ijg_jdhuff_start_pass_huff_decoder]
        mov qword[rbx], rax
        lea rax, [ijg_jdhuff_finish_pass_huff]
        mov qword[rbx + 16], rax
        cmp dword[r14 + 316], 0
        je ijg_jdhuff_LBB0_1
        mov rax, qword[r14 + 8]
        movsxd rdx, dword[r14 + 56]
        shl rdx, 8
        push 1
        pop rsi
        mov rdi, r14
        call qword[rax]
        mov qword[r14 + 192], rax
        xor ecx, ecx
ijg_jdhuff_LBB0_5:
        cmp ecx, dword[r14 + 56]
        jge ijg_jdhuff_LBB0_10
        xor edx, edx
ijg_jdhuff_LBB0_7:
        cmp edx, 256
        je ijg_jdhuff_LBB0_9
        or dword[rax + rdx], -1
        add rdx, 4
        jmp ijg_jdhuff_LBB0_7
ijg_jdhuff_LBB0_9:
        inc ecx
        add rax, rdx
        jmp ijg_jdhuff_LBB0_5
ijg_jdhuff_LBB0_10:
        xor eax, eax
ijg_jdhuff_LBB0_11:
        cmp rax, 4
        je ijg_jdhuff_LBB0_13
        and qword[rbx + 8*rax + 72], 0
        inc rax
        jmp ijg_jdhuff_LBB0_11
ijg_jdhuff_LBB0_1:
        push -32
        pop rax
ijg_jdhuff_LBB0_2:
        test rax, rax
        je ijg_jdhuff_LBB0_13
        and qword[rbx + rax + 176], 0
        and qword[rbx + rax + 144], 0
        add rax, 8
        jmp ijg_jdhuff_LBB0_2
ijg_jdhuff_LBB0_13:
        pop rbx
        pop r14
        pop rbp
        ret
ijg_jdhuff_start_pass_huff_decoder:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov r14, qword[rdi + 624]
        cmp dword[rdi + 316], 0
        mov eax, dword[rdi + 540]
        mov qword[rbp - 48], r14
        je ijg_jdhuff_LBB1_30
        mov ecx, dword[rbx + 544]
        test eax, eax
        je ijg_jdhuff_LBB1_2
        cmp ecx, eax
        jl ijg_jdhuff_LBB1_10
        cmp ecx, dword[rbx + 568]
        jg ijg_jdhuff_LBB1_10
        cmp dword[rbx + 448], 1
        je ijg_jdhuff_LBB1_6
        jmp ijg_jdhuff_LBB1_10
ijg_jdhuff_LBB1_30:
        test eax, eax
        jne ijg_jdhuff_LBB1_35
        cmp dword[rbx + 548], 0
        jne ijg_jdhuff_LBB1_35
        cmp dword[rbx + 552], 0
        je ijg_jdhuff_LBB1_33
ijg_jdhuff_LBB1_35:
        mov rax, qword[rbx]
        mov dword[rax + 40], 125
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
ijg_jdhuff_LBB1_36:
        cmp dword[rbx + 568], 63
        lea rax, [ijg_jdhuff_decode_mcu]
        lea rcx, [ijg_jdhuff_decode_mcu_sub]
        cmove rcx, rax
        mov qword[r14 + 8], rcx
        lea r12, [r14 + 112]
        lea r15, [r14 + 144]
        xor r13d, r13d
ijg_jdhuff_LBB1_37:
        movsxd rax, dword[rbx + 448]
        cmp r13, rax
        jge ijg_jdhuff_LBB1_38
        mov r14, qword[rbx + 8*r13 + 456]
        movsxd rdx, dword[r14 + 20]
        lea rcx, [r12 + 8*rdx]
        mov rdi, rbx
        push 1
        pop rsi
        call ijg_jdhuff_jpeg_make_d_derived_tbl
        cmp dword[rbx + 568], 0
        je ijg_jdhuff_LBB1_44
        movsxd rdx, dword[r14 + 24]
        lea rcx, [r15 + 8*rdx]
        mov rdi, rbx
        xor esi, esi
        call ijg_jdhuff_jpeg_make_d_derived_tbl
ijg_jdhuff_LBB1_44:
        mov rax, qword[rbp - 48]
        and dword[rax + 4*r13 + 44], 0
        inc r13
        jmp ijg_jdhuff_LBB1_37
ijg_jdhuff_LBB1_38:
        xor eax, eax
        push 6
        pop rcx
        push 2
        pop rsi
        push 3
        pop r8
        push 4
        pop r10
        push 5
        pop r13
        push 7
        pop r9
        lea r11, [ijg_jdhuff_jpeg_zigzag_order]
ijg_jdhuff_LBB1_39:
        movsxd rdx, dword[rbx + 496]
        cmp rax, rdx
        jge ijg_jdhuff_LBB1_94
        movsxd rdx, dword[rbx + 4*rax + 500]
        mov rdi, qword[rbx + 8*rdx + 456]
        movsxd rdx, dword[rdi + 20]
        mov r14, qword[rbp - 48]
        mov rdx, qword[r14 + 8*rdx + 112]
        mov qword[r14 + 8*rax + 176], rdx
        mov r12d, dword[rbx + 568]
        test r12d, r12d
        je ijg_jdhuff_LBB1_41
        movsxd rdx, dword[rdi + 24]
        mov rdx, qword[r15 + 8*rdx]
        jmp ijg_jdhuff_LBB1_46
ijg_jdhuff_LBB1_41:
        xor edx, edx
ijg_jdhuff_LBB1_46:
        mov r14, qword[rbp - 48]
        mov qword[r14 + 8*rax + 256], rdx
        cmp dword[rdi + 52], 0
        je ijg_jdhuff_LBB1_47
        push 1
        pop rdx
        test r12d, r12d
        je ijg_jdhuff_LBB1_92
        mov edx, dword[rdi + 36]
        mov edi, dword[rdi + 40]
        cmp r12d, 48
        je ijg_jdhuff_LBB1_81
        cmp r12d, 8
        je ijg_jdhuff_LBB1_60
        cmp r12d, 15
        je ijg_jdhuff_LBB1_66
        cmp r12d, 24
        je ijg_jdhuff_LBB1_71
        cmp r12d, 35
        je ijg_jdhuff_LBB1_76
        cmp r12d, 3
        jne ijg_jdhuff_LBB1_86
        lea r14d, [rdi - 3]
        push 1
        pop r12
        cmp r14d, -2
        jb ijg_jdhuff_LBB1_57
        dec edi
        mov r12d, edi
ijg_jdhuff_LBB1_57:
        lea r14d, [rdx - 3]
        push 1
        pop rdi
        cmp r14d, -2
        jb ijg_jdhuff_LBB1_59
        dec edx
        mov edi, edx
ijg_jdhuff_LBB1_59:
        movsxd rdx, r12d
        movsxd rdi, edi
        lea r14, [ijg_jdhuff_jpeg_zigzag_order2]
        lea rdx, [r14 + 8*rdx]
        jmp ijg_jdhuff_LBB1_91
ijg_jdhuff_LBB1_47:
        xor edx, edx
        jmp ijg_jdhuff_LBB1_92
ijg_jdhuff_LBB1_66:
        lea r14d, [rdi - 5]
        mov r12d, r8d
        cmp r14d, -4
        jb ijg_jdhuff_LBB1_68
        dec edi
        mov r12d, edi
ijg_jdhuff_LBB1_68:
        lea r14d, [rdx - 5]
        mov edi, r8d
        cmp r14d, -4
        jb ijg_jdhuff_LBB1_70
        dec edx
        mov edi, edx
ijg_jdhuff_LBB1_70:
        movsxd rdx, r12d
        movsxd rdi, edi
        shl rdx, 4
        lea r14, [ijg_jdhuff_jpeg_zigzag_order4]
        jmp ijg_jdhuff_LBB1_65
ijg_jdhuff_LBB1_76:
        lea r14d, [rdi - 7]
        mov r12d, r13d
        cmp r14d, -6
        jb ijg_jdhuff_LBB1_78
        dec edi
        mov r12d, edi
ijg_jdhuff_LBB1_78:
        lea r14d, [rdx - 7]
        mov edi, r13d
        cmp r14d, -6
        jb ijg_jdhuff_LBB1_80
        dec edx
        mov edi, edx
ijg_jdhuff_LBB1_80:
        movsxd rdx, r12d
        movsxd rdi, edi
        imul rdx, rdx, 24
        lea r14, [ijg_jdhuff_jpeg_zigzag_order6]
        jmp ijg_jdhuff_LBB1_65
ijg_jdhuff_LBB1_71:
        lea r14d, [rdi - 6]
        mov r12d, r10d
        cmp r14d, -5
        jb ijg_jdhuff_LBB1_73
        dec edi
        mov r12d, edi
ijg_jdhuff_LBB1_73:
        lea r14d, [rdx - 6]
        mov edi, r10d
        cmp r14d, -5
        jb ijg_jdhuff_LBB1_75
        dec edx
        mov edi, edx
ijg_jdhuff_LBB1_75:
        movsxd rdx, r12d
        movsxd rdi, edi
        imul rdx, rdx, 20
        lea r14, [ijg_jdhuff_jpeg_zigzag_order5]
        jmp ijg_jdhuff_LBB1_65
ijg_jdhuff_LBB1_86:
        lea r14d, [rdi - 9]
        mov r12d, r9d
        cmp r14d, -8
        jb ijg_jdhuff_LBB1_88
        dec edi
        mov r12d, edi
ijg_jdhuff_LBB1_88:
        lea r14d, [rdx - 9]
        mov edi, r9d
        cmp r14d, -8
        jb ijg_jdhuff_LBB1_90
        dec edx
        mov edi, edx
ijg_jdhuff_LBB1_90:
        movsxd rdx, r12d
        movsxd rdi, edi
        shl rdx, 5
        add rdx, r11
        jmp ijg_jdhuff_LBB1_91
ijg_jdhuff_LBB1_60:
        lea r14d, [rdi - 4]
        mov r12d, esi
        cmp r14d, -3
        jb ijg_jdhuff_LBB1_62
        dec edi
        mov r12d, edi
ijg_jdhuff_LBB1_62:
        lea r14d, [rdx - 4]
        mov edi, esi
        cmp r14d, -3
        jb ijg_jdhuff_LBB1_64
        dec edx
        mov edi, edx
ijg_jdhuff_LBB1_64:
        movsxd rdx, r12d
        movsxd rdi, edi
        imul rdx, rdx, 12
        lea r14, [ijg_jdhuff_jpeg_zigzag_order3]
        jmp ijg_jdhuff_LBB1_65
ijg_jdhuff_LBB1_81:
        lea r14d, [rdi - 8]
        mov r12d, ecx
        cmp r14d, -7
        jb ijg_jdhuff_LBB1_83
        dec edi
        mov r12d, edi
ijg_jdhuff_LBB1_83:
        lea r14d, [rdx - 8]
        mov edi, ecx
        cmp r14d, -7
        jb ijg_jdhuff_LBB1_85
        dec edx
        mov edi, edx
ijg_jdhuff_LBB1_85:
        movsxd rdx, r12d
        movsxd rdi, edi
        imul rdx, rdx, 28
        lea r14, [ijg_jdhuff_jpeg_zigzag_order7]
ijg_jdhuff_LBB1_65:
        add rdx, r14
ijg_jdhuff_LBB1_91:
        mov edx, dword[rdx + 4*rdi]
        inc edx
ijg_jdhuff_LBB1_92:
        mov rdi, qword[rbp - 48]
        mov dword[rdi + 4*rax + 336], edx
        inc rax
        jmp ijg_jdhuff_LBB1_39
ijg_jdhuff_LBB1_2:
        test ecx, ecx
        jne ijg_jdhuff_LBB1_10
ijg_jdhuff_LBB1_6:
        mov ecx, dword[rbx + 548]
        test ecx, ecx
        je ijg_jdhuff_LBB1_7
        dec ecx
        cmp ecx, dword[rbx + 552]
        je ijg_jdhuff_LBB1_9
        jmp ijg_jdhuff_LBB1_10
ijg_jdhuff_LBB1_7:
        mov ecx, dword[rbx + 552]
ijg_jdhuff_LBB1_9:
        cmp ecx, 14
        jl ijg_jdhuff_LBB1_11
ijg_jdhuff_LBB1_10:
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 17
        mov dword[rcx + 44], eax
        mov eax, dword[rbx + 544]
        mov rcx, qword[rbx]
        mov dword[rcx + 48], eax
        mov eax, dword[rbx + 548]
        mov rcx, qword[rbx]
        mov dword[rcx + 52], eax
        mov eax, dword[rbx + 552]
        mov rcx, qword[rbx]
        mov dword[rcx + 56], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdhuff_LBB1_11:
        xor r15d, r15d
        xor ecx, ecx
ijg_jdhuff_LBB1_12:
        movsxd rax, dword[rbx + 448]
        cmp rcx, rax
        jge ijg_jdhuff_LBB1_23
        mov rax, qword[rbx + 8*rcx + 456]
        movsxd r13, dword[rax + 4]
        mov r12, r13
        shl r12, 8
        add r12, qword[rbx + 192]
        mov eax, dword[rbx + 540]
        test eax, eax
        mov qword[rbp - 56], rcx
        je ijg_jdhuff_LBB1_14
        cmp dword[r12], 0
        jns ijg_jdhuff_LBB1_17
        mov rax, qword[rbx]
        mov dword[rax + 40], 118
        mov dword[rax + 44], r13d
        mov rax, qword[rbx]
        and dword[rax + 48], 0
        mov rax, qword[rbx]
        mov rdi, rbx
        push -1
        pop rsi
        call qword[rax + 8]
        mov eax, dword[rbx + 540]
        jmp ijg_jdhuff_LBB1_17
ijg_jdhuff_LBB1_14:
        xor eax, eax
ijg_jdhuff_LBB1_17:
        movsxd r14, eax
ijg_jdhuff_LBB1_18:
        movsxd rax, dword[rbx + 544]
        cmp r14, rax
        jg ijg_jdhuff_LBB1_22
        mov eax, dword[r12 + 4*r14]
        test eax, eax
        cmovle eax, r15d
        cmp dword[rbx + 548], eax
        je ijg_jdhuff_LBB1_21
        mov rax, qword[rbx]
        mov dword[rax + 40], 118
        mov dword[rax + 44], r13d
        mov rax, qword[rbx]
        mov dword[rax + 48], r14d
        mov rax, qword[rbx]
        mov rdi, rbx
        push -1
        pop rsi
        call qword[rax + 8]
ijg_jdhuff_LBB1_21:
        mov eax, dword[rbx + 552]
        mov dword[r12 + 4*r14], eax
        inc r14
        jmp ijg_jdhuff_LBB1_18
ijg_jdhuff_LBB1_22:
        mov rcx, qword[rbp - 56]
        inc rcx
        jmp ijg_jdhuff_LBB1_12
ijg_jdhuff_LBB1_23:
        cmp dword[rbx + 540], 0
        lea rcx, [ijg_jdhuff_decode_mcu_DC_first]
        lea rdx, [ijg_jdhuff_decode_mcu_AC_first]
        cmove rdx, rcx
        lea rcx, [ijg_jdhuff_decode_mcu_DC_refine]
        lea rsi, [ijg_jdhuff_decode_mcu_AC_refine]
        cmove rsi, rcx
        cmp dword[rbx + 548], 0
        cmove rsi, rdx
        mov r15, qword[rbp - 48]
        mov qword[r15 + 8], rsi
        lea r12, [r15 + 72]
        xor r13d, r13d
        push 1
        pop r14
ijg_jdhuff_LBB1_24:
        cdqe
        cmp r13, rax
        jge ijg_jdhuff_LBB1_93
        mov rax, qword[rbx + 8*r13 + 456]
        cmp dword[rbx + 540], 0
        je ijg_jdhuff_LBB1_26
        movsxd r15, dword[rax + 24]
        lea rcx, [r12 + 8*r15]
        mov rdi, rbx
        xor esi, esi
        mov edx, r15d
        call ijg_jdhuff_jpeg_make_d_derived_tbl
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 8*r15 + 72]
        mov r15, qword[rbp - 48]
        mov qword[r15 + 104], rax
        jmp ijg_jdhuff_LBB1_29
ijg_jdhuff_LBB1_26:
        cmp dword[rbx + 548], 0
        jne ijg_jdhuff_LBB1_29
        movsxd rdx, dword[rax + 20]
        lea rcx, [r12 + 8*rdx]
        mov rdi, rbx
        mov esi, r14d
        call ijg_jdhuff_jpeg_make_d_derived_tbl
ijg_jdhuff_LBB1_29:
        and dword[r15 + 4*r13 + 44], 0
        inc r13
        mov eax, dword[rbx + 448]
        jmp ijg_jdhuff_LBB1_24
ijg_jdhuff_LBB1_93:
        and dword[r15 + 40], 0
ijg_jdhuff_LBB1_94:
        mov rcx, qword[rbp - 48]
        and dword[rcx + 32], 0
        and qword[rcx + 24], 0
        and dword[rcx + 60], 0
        mov eax, dword[rbx + 372]
        mov dword[rcx + 64], eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdhuff_LBB1_33:
        cmp dword[rbx + 312], 0
        setne cl
        mov eax, dword[rbx + 544]
        cmp eax, 64
        setl dl
        or dl, cl
        cmp dl, 1
        jne ijg_jdhuff_LBB1_36
        cmp eax, dword[rbx + 568]
        jne ijg_jdhuff_LBB1_35
        jmp ijg_jdhuff_LBB1_36
ijg_jdhuff_finish_pass_huff:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 616]
        mov rsi, qword[rdi + 624]
        mov eax, dword[rsi + 32]
        push 8
        pop rdi
        cdq
        idiv edi
        add dword[rcx + 36], eax
        and dword[rsi + 32], 0
        pop rbp
        ret
ijg_jdhuff_decode_mcu_DC_first:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov qword[rbp - 136], rsi
        mov rbx, rdi
        mov r12, qword[rdi + 624]
        mov eax, dword[rdi + 552]
        mov dword[rbp - 44], eax
        cmp dword[rdi + 372], 0
        je ijg_jdhuff_LBB3_4
        cmp dword[r12 + 64], 0
        jne ijg_jdhuff_LBB3_4
        mov rdi, rbx
        call ijg_jdhuff_process_restart
        test eax, eax
        je ijg_jdhuff_LBB3_3
ijg_jdhuff_LBB3_4:
        cmp dword[r12 + 60], 0
        mov qword[rbp - 56], r12
        jne ijg_jdhuff_LBB3_24
        lea rdx, [rbp - 120]
        mov qword[rdx + 32], rbx
        mov rax, qword[rbx + 40]
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        mov rax, qword[rax + 8]
        mov qword[rdx + 8], rax
        mov rsi, qword[r12 + 24]
        mov edx, dword[r12 + 32]
        lea rax, [r12 + 40]
        mov qword[rbp - 128], rax
        mov eax, dword[r12 + 56]
        mov dword[rbp - 64], eax
        movups xmm0, dqword[r12 + 40]
        movaps dqword[rbp - 80], xmm0
        xor r14d, r14d
ijg_jdhuff_LBB3_6:
        movsxd rax, dword[rbx + 496]
        cmp r14, rax
        jge ijg_jdhuff_LBB3_23
        mov rax, qword[rbp - 136]
        mov rax, qword[rax + 8*r14]
        mov qword[rbp - 144], rax
        movsxd r15, dword[rbx + 4*r14 + 500]
        mov rax, qword[rbx + 8*r15 + 456]
        movsxd rax, dword[rax + 20]
        mov r13, qword[r12 + 8*rax + 72]
        cmp edx, 7
        jg ijg_jdhuff_LBB3_10
        xor r12d, r12d
        lea rdi, [rbp - 120]
        xor ecx, ecx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB3_26
        mov rsi, qword[rbp - 104]
        mov edx, dword[rbp - 96]
        push 1
        pop r8
        cmp edx, 8
        mov r12, qword[rbp - 56]
        jl ijg_jdhuff_LBB3_12
ijg_jdhuff_LBB3_10:
        lea ecx, [rdx - 8]
        mov rax, rsi
        sar rax, cl
        movzx eax, al
        mov ecx, eax
        mov ecx, dword[r13 + 4*rcx + 288]
        test ecx, ecx
        je ijg_jdhuff_LBB3_11
        sub edx, ecx
        movzx r13d, byte[r13 + rax + 1312]
        jmp ijg_jdhuff_LBB3_14
ijg_jdhuff_LBB3_11:
        push 9
        pop r8
ijg_jdhuff_LBB3_12:
        lea rdi, [rbp - 120]
        mov rcx, r13
        call ijg_jdhuff_jpeg_huff_decode
        test eax, eax
        js ijg_jdhuff_LBB3_3
        mov r13d, eax
        mov rsi, qword[rbp - 104]
        mov edx, dword[rbp - 96]
ijg_jdhuff_LBB3_14:
        test r13d, r13d
        je ijg_jdhuff_LBB3_15
        cmp edx, r13d
        jge ijg_jdhuff_LBB3_19
        lea rdi, [rbp - 120]
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB3_3
        mov rsi, qword[rbp - 104]
        mov edx, dword[rbp - 96]
ijg_jdhuff_LBB3_19:
        sub edx, r13d
        mov rax, rsi
        mov ecx, edx
        sar rax, cl
        mov ecx, r13d
        lea r8, [ijg_jdhuff_bmask]
        mov ecx, dword[r8 + 4*rcx]
        and eax, ecx
        dec r13d
        xor edi, edi
        cmp eax, dword[r8 + 4*r13]
        jg ijg_jdhuff_LBB3_21
        mov edi, ecx
ijg_jdhuff_LBB3_21:
        sub eax, edi
        jmp ijg_jdhuff_LBB3_22
ijg_jdhuff_LBB3_15:
        xor eax, eax
ijg_jdhuff_LBB3_22:
        add eax, dword[rbp + 4*r15 - 76]
        mov dword[rbp + 4*r15 - 76], eax
        mov ecx, dword[rbp - 44]
        shl eax, cl
        mov rcx, qword[rbp - 144]
        mov word[rcx], ax
        inc r14
        jmp ijg_jdhuff_LBB3_6
ijg_jdhuff_LBB3_3:
        xor r12d, r12d
        jmp ijg_jdhuff_LBB3_26
ijg_jdhuff_LBB3_23:
        mov rax, qword[rbp - 120]
        mov rcx, qword[rbx + 40]
        mov qword[rcx], rax
        mov rax, qword[rbp - 112]
        mov qword[rcx + 8], rax
        mov qword[r12 + 24], rsi
        mov dword[r12 + 32], edx
        mov eax, dword[rbp - 64]
        mov rcx, qword[rbp - 128]
        mov dword[rcx + 16], eax
        movaps xmm0, dqword[rbp - 80]
        movups dqword[rcx], xmm0
ijg_jdhuff_LBB3_24:
        push 1
        pop r12
        cmp dword[rbx + 372], 0
        je ijg_jdhuff_LBB3_26
        mov rax, qword[rbp - 56]
        dec dword[rax + 64]
ijg_jdhuff_LBB3_26:
        mov eax, r12d
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdhuff_decode_mcu_AC_first:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r15, rsi
        mov rbx, rdi
        mov r14, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        je ijg_jdhuff_LBB4_4
        cmp dword[r14 + 64], 0
        jne ijg_jdhuff_LBB4_4
        mov rdi, rbx
        call ijg_jdhuff_process_restart
        test eax, eax
        je ijg_jdhuff_LBB4_3
ijg_jdhuff_LBB4_4:
        cmp dword[r14 + 60], 0
        jne ijg_jdhuff_LBB4_8
        mov r12d, dword[r14 + 40]
        test r12d, r12d
        je ijg_jdhuff_LBB4_11
        dec r12d
        jmp ijg_jdhuff_LBB4_7
ijg_jdhuff_LBB4_11:
        lea rdx, [rbp - 96]
        mov qword[rdx + 32], rbx
        mov rax, qword[rbx + 40]
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        mov rax, qword[rax + 8]
        mov qword[rdx + 8], rax
        mov rsi, qword[r14 + 24]
        mov edx, dword[r14 + 32]
        mov rax, r14
        mov r14d, dword[rbx + 540]
        mov ecx, dword[rbx + 544]
        mov dword[rbp - 56], ecx
        mov ecx, dword[rbx + 552]
        mov dword[rbp - 52], ecx
        mov rcx, qword[rbx + 560]
        mov qword[rbp - 112], rcx
        mov rcx, qword[r15]
        mov qword[rbp - 104], rcx
        mov qword[rbp - 48], rax
        mov r13, qword[rax + 104]
        mov qword[rbp - 120], r13
        xor r12d, r12d
ijg_jdhuff_LBB4_12:
        cmp r14d, dword[rbp - 56]
        jg ijg_jdhuff_LBB4_13
        cmp edx, 7
        jg ijg_jdhuff_LBB4_17
        xor r15d, r15d
        lea rdi, [rbp - 96]
        xor ecx, ecx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB4_10
        mov rsi, qword[rbp - 80]
        mov edx, dword[rbp - 72]
        push 1
        pop r8
        cmp edx, 8
        jl ijg_jdhuff_LBB4_19
ijg_jdhuff_LBB4_17:
        lea ecx, [rdx - 8]
        mov rax, rsi
        sar rax, cl
        movzx eax, al
        mov ecx, eax
        mov ecx, dword[r13 + 4*rcx + 288]
        test ecx, ecx
        je ijg_jdhuff_LBB4_18
        sub edx, ecx
        movzx eax, byte[r13 + rax + 1312]
        jmp ijg_jdhuff_LBB4_21
ijg_jdhuff_LBB4_18:
        push 9
        pop r8
ijg_jdhuff_LBB4_19:
        lea rdi, [rbp - 96]
        mov rcx, r13
        call ijg_jdhuff_jpeg_huff_decode
        test eax, eax
        js ijg_jdhuff_LBB4_3
        mov rsi, qword[rbp - 80]
        mov edx, dword[rbp - 72]
ijg_jdhuff_LBB4_21:
        mov r13d, eax
        shr r13d, 4
        mov r15d, eax
        and r15d, 15
        je ijg_jdhuff_LBB4_28
        cmp edx, r15d
        jge ijg_jdhuff_LBB4_25
        lea rdi, [rbp - 96]
        mov ecx, r15d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB4_3
        mov rsi, qword[rbp - 80]
        mov edx, dword[rbp - 72]
ijg_jdhuff_LBB4_25:
        sub edx, r15d
        mov rax, rsi
        mov ecx, edx
        sar rax, cl
        mov ecx, r15d
        lea r8, [ijg_jdhuff_bmask]
        mov ecx, dword[r8 + 4*rcx]
        and eax, ecx
        dec r15d
        xor edi, edi
        cmp eax, dword[r8 + 4*r15]
        jg ijg_jdhuff_LBB4_27
        mov edi, ecx
ijg_jdhuff_LBB4_27:
        sub eax, edi
        mov ecx, dword[rbp - 52]
        shl eax, cl
        add r13d, r14d
        movsxd rcx, r13d
        mov rdi, qword[rbp - 112]
        movsxd rcx, dword[rdi + 4*rcx]
        mov rdi, qword[rbp - 104]
        mov word[rdi + 2*rcx], ax
        jmp ijg_jdhuff_LBB4_36
ijg_jdhuff_LBB4_28:
        cmp r13d, 15
        jne ijg_jdhuff_LBB4_29
        add r14d, 15
        mov r13d, r14d
ijg_jdhuff_LBB4_36:
        inc r13d
        mov r14d, r13d
        mov r13, qword[rbp - 120]
        jmp ijg_jdhuff_LBB4_12
ijg_jdhuff_LBB4_29:
        cmp eax, 16
        jae ijg_jdhuff_LBB4_30
ijg_jdhuff_LBB4_13:
        mov r14, qword[rbp - 48]
ijg_jdhuff_LBB4_34:
        mov rax, qword[rbp - 96]
        mov rcx, qword[rbx + 40]
        mov qword[rcx], rax
        mov rax, qword[rbp - 88]
        mov qword[rcx + 8], rax
        mov qword[r14 + 24], rsi
        mov dword[r14 + 32], edx
ijg_jdhuff_LBB4_7:
        mov dword[r14 + 40], r12d
ijg_jdhuff_LBB4_8:
        push 1
        pop r15
        cmp dword[rbx + 372], 0
        je ijg_jdhuff_LBB4_10
        dec dword[r14 + 64]
ijg_jdhuff_LBB4_10:
        mov eax, r15d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdhuff_LBB4_30:
        cmp edx, r13d
        mov r14, qword[rbp - 48]
        jge ijg_jdhuff_LBB4_33
        lea rdi, [rbp - 96]
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB4_3
        mov rsi, qword[rbp - 80]
        mov edx, dword[rbp - 72]
ijg_jdhuff_LBB4_33:
        sub edx, r13d
        mov rax, rsi
        mov ecx, edx
        sar rax, cl
        mov edi, r13d
        push -1
        pop r12
        mov ecx, r13d
        shl r12d, cl
        lea rcx, [ijg_jdhuff_bmask]
        and eax, dword[rcx + 4*rdi]
        not r12d
        add r12d, eax
        jmp ijg_jdhuff_LBB4_34
ijg_jdhuff_LBB4_3:
        xor r15d, r15d
        jmp ijg_jdhuff_LBB4_10
ijg_jdhuff_decode_mcu_DC_refine:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14, rsi
        mov rbx, rdi
        mov r15, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        je ijg_jdhuff_LBB5_4
        cmp dword[r15 + 64], 0
        jne ijg_jdhuff_LBB5_4
        mov rdi, rbx
        call ijg_jdhuff_process_restart
        test eax, eax
        je ijg_jdhuff_LBB5_3
ijg_jdhuff_LBB5_4:
        lea rdx, [rbp - 88]
        mov qword[rdx + 32], rbx
        mov rax, qword[rbx + 40]
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        mov rax, qword[rax + 8]
        mov qword[rdx + 8], rax
        mov rsi, qword[r15 + 24]
        mov qword[rbp - 48], r15
        mov edx, dword[r15 + 32]
        mov cl, byte[rbx + 552]
        push 1
        pop r13
        mov r15d, r13d
        shl r15d, cl
        xor r12d, r12d
ijg_jdhuff_LBB5_5:
        movsxd rax, dword[rbx + 496]
        cmp r12, rax
        jge ijg_jdhuff_LBB5_12
        test edx, edx
        jg ijg_jdhuff_LBB5_9
        lea rdi, [rbp - 88]
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB5_3
        mov rsi, qword[rbp - 72]
        mov edx, dword[rbp - 64]
ijg_jdhuff_LBB5_9:
        dec edx
        bt rsi, rdx
        jae ijg_jdhuff_LBB5_11
        mov rax, qword[r14 + 8*r12]
        or word[rax], r15w
ijg_jdhuff_LBB5_11:
        inc r12
        jmp ijg_jdhuff_LBB5_5
ijg_jdhuff_LBB5_12:
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbx + 40]
        mov qword[rcx], rax
        mov rax, qword[rbp - 80]
        mov qword[rcx + 8], rax
        mov rax, qword[rbp - 48]
        mov qword[rax + 24], rsi
        mov dword[rax + 32], edx
        cmp dword[rbx + 372], 0
        je ijg_jdhuff_LBB5_14
        dec dword[rax + 64]
        jmp ijg_jdhuff_LBB5_14
ijg_jdhuff_LBB5_3:
        xor r13d, r13d
ijg_jdhuff_LBB5_14:
        mov eax, r13d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdhuff_decode_mcu_AC_refine:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 376
        mov r12, rsi
        mov r14, rdi
        mov rbx, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        je ijg_jdhuff_LBB6_4
        cmp dword[rbx + 64], 0
        jne ijg_jdhuff_LBB6_4
        mov rdi, r14
        call ijg_jdhuff_process_restart
        test eax, eax
        je ijg_jdhuff_LBB6_3
ijg_jdhuff_LBB6_4:
        cmp dword[rbx + 60], 0
        jne ijg_jdhuff_LBB6_58
        movsxd rdi, dword[r14 + 544]
        mov cl, byte[r14 + 552]
        mov r13d, 65536
        shl r13d, cl
        mov r8d, r13d
        sar r8d, 16
        mov r9, qword[r14 + 560]
        mov qword[rbp - 96], r14
        mov rax, qword[r14 + 40]
        mov rcx, qword[rax]
        mov qword[rbp - 128], rcx
        mov rax, qword[rax + 8]
        mov qword[rbp - 120], rax
        mov r10, qword[rbx + 24]
        mov r15d, dword[rbx + 32]
        mov ecx, dword[rbx + 40]
        mov rsi, qword[r12]
        mov rax, rbx
        mov ebx, dword[r14 + 540]
        mov dword[rbp - 60], 0
        mov dword[rbp - 56], ecx
        test ecx, ecx
        mov qword[rbp - 144], r14
        mov qword[rbp - 48], rsi
        mov qword[rbp - 80], rdi
        mov dword[rbp - 52], r8d
        mov qword[rbp - 72], r9
        mov qword[rbp - 152], rax
        je ijg_jdhuff_LBB6_6
ijg_jdhuff_LBB6_35:
        movsxd rbx, ebx
        mov r14d, r8d
        neg r14d
        dec rbx
        push 1
        pop r12
ijg_jdhuff_LBB6_36:
        movsxd r13, dword[r9 + 4*rbx + 4]
        cmp word[rsi + 2*r13], 0
        je ijg_jdhuff_LBB6_43
        test r15d, r15d
        jg ijg_jdhuff_LBB6_40
        lea rdi, [rbp - 128]
        mov rsi, r10
        mov edx, r15d
        mov ecx, r12d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB6_9
        mov r10, qword[rbp - 112]
        mov r15d, dword[rbp - 104]
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 80]
        mov r8d, dword[rbp - 52]
        mov r9, qword[rbp - 72]
ijg_jdhuff_LBB6_40:
        dec r15d
        bt r10, r15
        jae ijg_jdhuff_LBB6_43
        movsx eax, word[rsi + 2*r13]
        test r8d, eax
        jne ijg_jdhuff_LBB6_43
        test ax, ax
        mov ecx, r8d
        cmovs ecx, r14d
        add ecx, eax
        mov word[rsi + 2*r13], cx
ijg_jdhuff_LBB6_43:
        inc rbx
        cmp rbx, rdi
        jl ijg_jdhuff_LBB6_36
        mov edx, dword[rbp - 56]
        dec edx
        mov r14, qword[rbp - 144]
ijg_jdhuff_LBB6_57:
        mov rax, qword[rbp - 128]
        mov rcx, qword[r14 + 40]
        mov qword[rcx], rax
        mov rax, qword[rbp - 120]
        mov qword[rcx + 8], rax
        mov rbx, qword[rbp - 152]
        mov qword[rbx + 24], r10
        mov dword[rbx + 32], r15d
        mov dword[rbx + 40], edx
ijg_jdhuff_LBB6_58:
        push 1
        pop rax
        cmp dword[r14 + 372], 0
        je ijg_jdhuff_LBB6_60
        dec dword[rbx + 64]
        jmp ijg_jdhuff_LBB6_60
ijg_jdhuff_LBB6_6:
        mov r12, qword[rax + 104]
        neg r13d
        sar r13d, 16
        neg r8d
        mov dword[rbp - 56], r8d
        mov dword[rbp - 60], 0
        mov dword[rbp - 84], r13d
        mov qword[rbp - 160], r12
ijg_jdhuff_LBB6_7:
        cmp r15d, 7
        jg ijg_jdhuff_LBB6_13
        lea rdi, [rbp - 128]
        mov rsi, r10
        mov edx, r15d
        xor ecx, ecx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB6_9
        mov r10, qword[rbp - 112]
        mov r15d, dword[rbp - 104]
        push 1
        pop r8
        cmp r15d, 8
        mov r9, qword[rbp - 72]
        jl ijg_jdhuff_LBB6_15
ijg_jdhuff_LBB6_13:
        lea ecx, [r15 - 8]
        mov rax, r10
        sar rax, cl
        movzx eax, al
        mov ecx, eax
        mov ecx, dword[r12 + 4*rcx + 288]
        test ecx, ecx
        je ijg_jdhuff_LBB6_14
        sub r15d, ecx
        movzx eax, byte[r12 + rax + 1312]
        mov rsi, qword[rbp - 48]
        jmp ijg_jdhuff_LBB6_17
ijg_jdhuff_LBB6_14:
        push 9
        pop r8
ijg_jdhuff_LBB6_15:
        lea rdi, [rbp - 128]
        mov rsi, r10
        mov edx, r15d
        mov rcx, r12
        call ijg_jdhuff_jpeg_huff_decode
        test eax, eax
        js ijg_jdhuff_LBB6_9
        mov r10, qword[rbp - 112]
        mov r15d, dword[rbp - 104]
        mov rsi, qword[rbp - 48]
        mov r9, qword[rbp - 72]
ijg_jdhuff_LBB6_17:
        mov r12d, eax
        shr r12d, 4
        mov ecx, eax
        and ecx, 15
        mov rdi, qword[rbp - 80]
        mov r8d, dword[rbp - 52]
        je ijg_jdhuff_LBB6_32
        cmp ecx, 1
        je ijg_jdhuff_LBB6_20
        mov rax, qword[r14]
        mov dword[rax + 40], 121
        mov rdi, r14
        push -1
        pop rsi
        mov r14, r10
        call qword[rax + 8]
        mov r10, r14
        mov r9, qword[rbp - 72]
        mov r8d, dword[rbp - 52]
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 48]
ijg_jdhuff_LBB6_20:
        test r15d, r15d
        jg ijg_jdhuff_LBB6_23
        lea rdi, [rbp - 128]
        mov rsi, r10
        mov edx, r15d
        push 1
        pop rcx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB6_9
        mov r10, qword[rbp - 112]
        mov r15d, dword[rbp - 104]
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 80]
        mov r8d, dword[rbp - 52]
        mov r9, qword[rbp - 72]
ijg_jdhuff_LBB6_23:
        dec r15d
        bt r10, r15
        mov eax, r8d
        cmovae eax, r13d
        mov dword[rbp - 88], eax
        jmp ijg_jdhuff_LBB6_24
ijg_jdhuff_LBB6_32:
        mov dword[rbp - 88], 0
        cmp r12d, 15
        jne ijg_jdhuff_LBB6_33
ijg_jdhuff_LBB6_24:
        movsxd r14, ebx
        cmp r14d, edi
        mov eax, edi
        cmovg eax, r14d
        inc eax
        mov dword[rbp - 132], eax
        dec r14
ijg_jdhuff_LBB6_25:
        movsxd r13, dword[r9 + 4*r14 + 4]
        cmp word[rsi + 2*r13], 0
        je ijg_jdhuff_LBB6_49
        test r15d, r15d
        jg ijg_jdhuff_LBB6_29
        lea rdi, [rbp - 128]
        mov rsi, r10
        mov edx, r15d
        push 1
        pop rcx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB6_9
        mov r10, qword[rbp - 112]
        mov r15d, dword[rbp - 104]
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 80]
        mov r8d, dword[rbp - 52]
        mov r9, qword[rbp - 72]
ijg_jdhuff_LBB6_29:
        dec r15d
        bt r10, r15
        jae ijg_jdhuff_LBB6_51
        movsx eax, word[rsi + 2*r13]
        test r8d, eax
        jne ijg_jdhuff_LBB6_51
        test ax, ax
        mov ecx, r8d
        cmovs ecx, dword[rbp - 56]
        add ecx, eax
        mov word[rsi + 2*r13], cx
        jmp ijg_jdhuff_LBB6_51
ijg_jdhuff_LBB6_49:
        test r12d, r12d
        jle ijg_jdhuff_LBB6_53
        dec r12d
ijg_jdhuff_LBB6_51:
        inc ebx
        inc r14
        cmp r14, rdi
        jl ijg_jdhuff_LBB6_25
        mov eax, dword[rbp - 132]
        mov ebx, eax
ijg_jdhuff_LBB6_53:
        mov ecx, dword[rbp - 88]
        test ecx, ecx
        mov r14, qword[rbp - 144]
        mov r12, qword[rbp - 160]
        je ijg_jdhuff_LBB6_55
        movsxd rax, ebx
        movsxd rax, dword[r9 + 4*rax]
        mov word[rsi + 2*rax], cx
        mov edx, dword[rbp - 60]
        movsxd rcx, edx
        inc edx
        mov dword[rbp - 60], edx
        mov dword[rbp + 4*rcx - 416], eax
ijg_jdhuff_LBB6_55:
        mov r13d, dword[rbp - 84]
        cmp ebx, edi
        lea eax, [rbx + 1]
        mov ebx, eax
        jl ijg_jdhuff_LBB6_7
ijg_jdhuff_LBB6_56:
        xor edx, edx
        jmp ijg_jdhuff_LBB6_57
ijg_jdhuff_LBB6_33:
        push 1
        pop r13
        mov ecx, r12d
        shl r13d, cl
        cmp eax, 16
        jb ijg_jdhuff_LBB6_34
        cmp r15d, r12d
        jge ijg_jdhuff_LBB6_48
        lea rdi, [rbp - 128]
        mov rsi, r10
        mov edx, r15d
        mov ecx, r12d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB6_9
        mov r10, qword[rbp - 112]
        mov r15d, dword[rbp - 104]
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 80]
        mov r8d, dword[rbp - 52]
        mov r9, qword[rbp - 72]
ijg_jdhuff_LBB6_48:
        sub r15d, r12d
        mov rax, r10
        mov ecx, r15d
        sar rax, cl
        mov ecx, r12d
        lea rdx, [ijg_jdhuff_bmask]
        and eax, dword[rdx + 4*rcx]
        add r13d, eax
        je ijg_jdhuff_LBB6_56
ijg_jdhuff_LBB6_34:
        mov dword[rbp - 56], r13d
        jmp ijg_jdhuff_LBB6_35
ijg_jdhuff_LBB6_9:
        mov rdx, qword[rbp - 48]
        movsxd rax, dword[rbp - 60]
ijg_jdhuff_LBB6_10:
        sub rax, 1
        jb ijg_jdhuff_LBB6_3
        movsxd rcx, dword[rbp + 4*rax - 416]
        and word[rdx + 2*rcx], 0
        jmp ijg_jdhuff_LBB6_10
ijg_jdhuff_LBB6_3:
        xor eax, eax
ijg_jdhuff_LBB6_60:
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdhuff_jpeg_make_d_derived_tbl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1336
        mov r13, rcx
        mov r12d, edx
        mov r14d, esi
        mov rbx, rdi
        cmp edx, 4
        jb ijg_jdhuff_LBB7_2
        mov rax, qword[rbx]
        mov dword[rax + 40], 52
        mov dword[rax + 44], r12d
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdhuff_LBB7_2:
        xor eax, eax
        test r14d, r14d
        sete al
        movsxd rcx, r12d
        shl eax, 5
        add rax, rbx
        mov r15, qword[rax + 8*rcx + 232]
        test r15, r15
        jne ijg_jdhuff_LBB7_4
        mov rdi, rbx
        mov esi, r14d
        mov edx, r12d
        call jpeg_std_huff_table
        mov r15, rax
ijg_jdhuff_LBB7_4:
        mov dword[rbp - 52], r14d
        mov r12, qword[r13]
        test r12, r12
        jne ijg_jdhuff_LBB7_6
        mov rax, qword[rbx + 8]
        push 1
        pop rsi
        mov edx, 1568
        mov rdi, rbx
        call qword[rax]
        mov r12, rax
        mov qword[r13], rax
ijg_jdhuff_LBB7_6:
        mov qword[rbp - 48], rbx
        mov qword[r12 + 280], r15
        xor eax, eax
        push 1
        pop rbx
ijg_jdhuff_LBB7_7:
        movsxd r13, eax
        cmp rbx, 17
        mov qword[rbp - 72], rax
        je ijg_jdhuff_LBB7_14
        movzx r14d, byte[r15 + rbx]
        add eax, r14d
        cmp eax, 257
        jl ijg_jdhuff_LBB7_10
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 9
        call qword[rax]
ijg_jdhuff_LBB7_10:
        lea rcx, [1*r13 - 336]
        add rcx, rbp
        xor eax, eax
ijg_jdhuff_LBB7_11:
        cmp r14d, eax
        je ijg_jdhuff_LBB7_13
        mov byte[rcx + rax], bl
        inc rax
        jmp ijg_jdhuff_LBB7_11
ijg_jdhuff_LBB7_13:
        mov rcx, qword[rbp - 72]
        add ecx, eax
        mov rax, rcx
        inc rbx
        jmp ijg_jdhuff_LBB7_7
ijg_jdhuff_LBB7_14:
        mov byte[rbp + r13 - 336], 0
        mov al, byte[rbp - 336]
        movsx ecx, al
        xor r14d, r14d
        mov rsi, 4294967296
        push 1
        pop rbx
        xor edx, edx
ijg_jdhuff_LBB7_15:
        test al, al
        je ijg_jdhuff_LBB7_22
        mov r13, r14
        shl r13, 32
        movsxd r14, r14d
        lea edi, [rdx + rdx]
ijg_jdhuff_LBB7_17:
        movsx eax, al
        cmp ecx, eax
        jne ijg_jdhuff_LBB7_19
        mov dword[rbp + 4*r14 - 1376], edx
        mov al, byte[rbp + r14 - 335]
        inc r14
        inc edx
        add r13, rsi
        add edi, 2
        jmp ijg_jdhuff_LBB7_17
ijg_jdhuff_LBB7_19:
        mov eax, edx
        mov rdx, rbx
        shl rdx, cl
        cmp rdx, rax
        jg ijg_jdhuff_LBB7_21
        mov dword[rbp - 56], edi
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 9
        mov dword[rbp - 60], ecx
        call qword[rax]
        mov edi, dword[rbp - 56]
        mov rsi, 4294967296
        mov ecx, dword[rbp - 60]
ijg_jdhuff_LBB7_21:
        inc ecx
        sar r13, 32
        mov al, byte[rbp + r13 - 336]
        mov edx, edi
        jmp ijg_jdhuff_LBB7_15
ijg_jdhuff_LBB7_22:
        xor eax, eax
        push -1
        pop rcx
        xor edx, edx
ijg_jdhuff_LBB7_23:
        cmp rax, 16
        je ijg_jdhuff_LBB7_28
        cmp byte[r15 + rax + 1], 0
        je ijg_jdhuff_LBB7_25
        movsxd rsi, edx
        mov edx, dword[rbp + 4*rsi - 1376]
        mov rdi, rsi
        sub rdi, rdx
        mov qword[r12 + 8*rax + 152], rdi
        movzx edx, byte[r15 + rax + 1]
        add rdx, rsi
        mov esi, dword[rbp + 4*rdx - 1380]
        jmp ijg_jdhuff_LBB7_27
ijg_jdhuff_LBB7_25:
        mov rsi, rcx
ijg_jdhuff_LBB7_27:
        mov qword[r12 + 8*rax + 8], rsi
        inc rax
        jmp ijg_jdhuff_LBB7_23
ijg_jdhuff_LBB7_28:
        mov qword[r12 + 136], 1048575
        lea rdi, [r12 + 288]
        xor r14d, r14d
        mov edx, 1024
        xor esi, esi
        call memset
        push 8
        pop rax
        push 1
        pop rdx
ijg_jdhuff_LBB7_29:
        cmp rbx, 9
        je ijg_jdhuff_LBB7_37
        mov ecx, eax
        sub ecx, ebx
        mov esi, edx
        shl esi, cl
        movsxd r14, r14d
        mov edi, edx
ijg_jdhuff_LBB7_31:
        movzx r8d, byte[r15 + rbx]
        cmp edi, r8d
        ja ijg_jdhuff_LBB7_36
        mov r8d, dword[rbp + 4*r14 - 1376]
        shl r8d, cl
        movsxd r8, r8d
        mov r9d, esi
ijg_jdhuff_LBB7_33:
        test r9d, r9d
        jle ijg_jdhuff_LBB7_35
        mov dword[r12 + 4*r8 + 288], ebx
        mov r10b, byte[r15 + r14 + 17]
        mov byte[r12 + r8 + 1312], r10b
        inc r8
        dec r9d
        jmp ijg_jdhuff_LBB7_33
ijg_jdhuff_LBB7_35:
        inc edi
        inc r14
        jmp ijg_jdhuff_LBB7_31
ijg_jdhuff_LBB7_36:
        inc rbx
        jmp ijg_jdhuff_LBB7_29
ijg_jdhuff_LBB7_37:
        cmp dword[rbp - 52], 0
        mov r14, qword[rbp - 48]
        mov rax, qword[rbp - 72]
        je ijg_jdhuff_LBB7_43
        xor ebx, ebx
        test eax, eax
        cmovle eax, ebx
ijg_jdhuff_LBB7_39:
        cmp rax, rbx
        je ijg_jdhuff_LBB7_43
        cmp byte[r15 + rbx + 17], 16
        jb ijg_jdhuff_LBB7_42
        mov r12, rax
        mov rax, qword[r14]
        mov dword[rax + 40], 9
        mov rdi, r14
        call qword[rax]
        mov rax, r12
ijg_jdhuff_LBB7_42:
        inc rbx
        jmp ijg_jdhuff_LBB7_39
ijg_jdhuff_LBB7_43:
        add rsp, 1336
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdhuff_decode_mcu_sub:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r15, rsi
        mov r14, rdi
        mov rbx, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        je ijg_jdhuff_LBB8_4
        cmp dword[rbx + 64], 0
        jne ijg_jdhuff_LBB8_4
        mov rdi, r14
        call ijg_jdhuff_process_restart
        test eax, eax
        je ijg_jdhuff_LBB8_3
ijg_jdhuff_LBB8_4:
        cmp dword[rbx + 60], 0
        je ijg_jdhuff_LBB8_5
ijg_jdhuff_LBB8_64:
        push 1
        pop r13
        cmp dword[r14 + 372], 0
        je ijg_jdhuff_LBB8_66
        dec dword[rbx + 64]
        jmp ijg_jdhuff_LBB8_66
ijg_jdhuff_LBB8_5:
        mov rax, qword[r14 + 560]
        mov qword[rbp - 168], rax
        mov eax, dword[r14 + 568]
        mov dword[rbp - 92], eax
        lea rdx, [rbp - 80]
        mov qword[rdx + 32], r14
        mov rax, qword[r14 + 40]
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        mov rax, qword[rax + 8]
        mov qword[rdx + 8], rax
        mov rsi, qword[rbx + 24]
        mov edx, dword[rbx + 32]
        lea rax, [rbx + 40]
        mov qword[rbp - 152], rax
        mov eax, dword[rbx + 56]
        mov dword[rbp - 128], eax
        movups xmm0, dqword[rbx + 40]
        movaps dqword[rbp - 144], xmm0
        xor ecx, ecx
        mov qword[rbp - 104], rbx
        mov qword[rbp - 112], r14
        mov qword[rbp - 160], r15
ijg_jdhuff_LBB8_6:
        movsxd rax, dword[r14 + 496]
        cmp rcx, rax
        jge ijg_jdhuff_LBB8_63
        mov rax, qword[r15 + 8*rcx]
        mov qword[rbp - 120], rax
        mov qword[rbp - 88], rcx
        mov r12, qword[rbx + 8*rcx + 176]
        cmp edx, 7
        jg ijg_jdhuff_LBB8_8
        xor r13d, r13d
        lea r15, [rbp - 80]
        mov rdi, r15
        xor ecx, ecx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB8_66
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
        push 1
        pop r8
        cmp edx, 8
        mov rbx, qword[rbp - 104]
        jge ijg_jdhuff_LBB8_11
        jmp ijg_jdhuff_LBB8_13
ijg_jdhuff_LBB8_8:
        lea r15, [rbp - 80]
ijg_jdhuff_LBB8_11:
        lea ecx, [rdx - 8]
        mov rax, rsi
        sar rax, cl
        movzx eax, al
        mov ecx, eax
        mov ecx, dword[r12 + 4*rcx + 288]
        test ecx, ecx
        je ijg_jdhuff_LBB8_12
        sub edx, ecx
        movzx r13d, byte[r12 + rax + 1312]
        jmp ijg_jdhuff_LBB8_15
ijg_jdhuff_LBB8_12:
        push 9
        pop r8
ijg_jdhuff_LBB8_13:
        mov rdi, r15
        mov rcx, r12
        call ijg_jdhuff_jpeg_huff_decode
        test eax, eax
        js ijg_jdhuff_LBB8_3
        mov r13d, eax
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB8_15:
        mov rax, qword[rbp - 88]
        mov r12, qword[rbx + 8*rax + 256]
        mov r14d, dword[rbx + 4*rax + 336]
        test r14d, r14d
        je ijg_jdhuff_LBB8_41
        test r13d, r13d
        je ijg_jdhuff_LBB8_17
        cmp edx, r13d
        jge ijg_jdhuff_LBB8_21
        mov rdi, r15
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB8_3
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB8_21:
        sub edx, r13d
        mov rax, rsi
        mov ecx, edx
        sar rax, cl
        mov ecx, r13d
        lea rdi, [ijg_jdhuff_bmask]
        mov ecx, dword[rdi + 4*rcx]
        and eax, ecx
        dec r13d
        cmp eax, dword[rdi + 4*r13]
        mov edi, 0
        cmovg ecx, edi
        sub eax, ecx
        jmp ijg_jdhuff_LBB8_22
ijg_jdhuff_LBB8_41:
        test r13d, r13d
        je ijg_jdhuff_LBB8_46
        cmp edx, r13d
        jge ijg_jdhuff_LBB8_45
        mov rdi, r15
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB8_3
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB8_45:
        sub edx, r13d
ijg_jdhuff_LBB8_46:
        push 1
        pop rax
        mov ebx, eax
ijg_jdhuff_LBB8_47:
        cmp ebx, dword[rbp - 92]
        jg ijg_jdhuff_LBB8_62
        cmp edx, 7
        jg ijg_jdhuff_LBB8_51
        xor r13d, r13d
        mov rdi, r15
        xor ecx, ecx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB8_66
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
        push 1
        pop r8
        cmp edx, 8
        jl ijg_jdhuff_LBB8_53
ijg_jdhuff_LBB8_51:
        lea ecx, [rdx - 8]
        mov rax, rsi
        sar rax, cl
        movzx eax, al
        mov ecx, eax
        mov ecx, dword[r12 + 4*rcx + 288]
        test ecx, ecx
        je ijg_jdhuff_LBB8_52
        sub edx, ecx
        movzx r13d, byte[r12 + rax + 1312]
        jmp ijg_jdhuff_LBB8_55
ijg_jdhuff_LBB8_52:
        push 9
        pop r8
ijg_jdhuff_LBB8_53:
        mov rdi, r15
        mov rcx, r12
        call ijg_jdhuff_jpeg_huff_decode
        test eax, eax
        js ijg_jdhuff_LBB8_3
        mov r13d, eax
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB8_55:
        mov r14d, r13d
        shr r14d, 4
        and r13d, 15
        je ijg_jdhuff_LBB8_60
        cmp edx, r13d
        jge ijg_jdhuff_LBB8_59
        mov rdi, r15
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB8_3
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB8_59:
        sub edx, r13d
        jmp ijg_jdhuff_LBB8_61
ijg_jdhuff_LBB8_60:
        cmp r14d, 15
        jne ijg_jdhuff_LBB8_62
ijg_jdhuff_LBB8_61:
        add ebx, r14d
        inc ebx
        jmp ijg_jdhuff_LBB8_47
ijg_jdhuff_LBB8_17:
        xor eax, eax
ijg_jdhuff_LBB8_22:
        mov rcx, qword[rbp - 112]
        mov rdi, qword[rbp - 88]
        movsxd rcx, dword[rcx + 4*rdi + 500]
        add eax, dword[rbp + 4*rcx - 140]
        mov dword[rbp + 4*rcx - 140], eax
        mov rcx, qword[rbp - 120]
        mov word[rcx], ax
        push 1
        pop rax
        mov ebx, eax
ijg_jdhuff_LBB8_23:
        cmp ebx, r14d
        jge ijg_jdhuff_LBB8_47
        cmp edx, 7
        jg ijg_jdhuff_LBB8_27
        xor r13d, r13d
        mov rdi, r15
        xor ecx, ecx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB8_66
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
        push 1
        pop r8
        cmp edx, 8
        jl ijg_jdhuff_LBB8_29
ijg_jdhuff_LBB8_27:
        lea ecx, [rdx - 8]
        mov rax, rsi
        sar rax, cl
        movzx eax, al
        mov ecx, eax
        mov ecx, dword[r12 + 4*rcx + 288]
        test ecx, ecx
        je ijg_jdhuff_LBB8_28
        sub edx, ecx
        movzx r13d, byte[r12 + rax + 1312]
        jmp ijg_jdhuff_LBB8_31
ijg_jdhuff_LBB8_28:
        push 9
        pop r8
ijg_jdhuff_LBB8_29:
        mov rdi, r15
        mov rcx, r12
        call ijg_jdhuff_jpeg_huff_decode
        test eax, eax
        js ijg_jdhuff_LBB8_3
        mov r13d, eax
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB8_31:
        mov r15d, r13d
        shr r15d, 4
        and r13d, 15
        je ijg_jdhuff_LBB8_38
        cmp edx, r13d
        jge ijg_jdhuff_LBB8_35
        lea rdi, [rbp - 80]
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB8_3
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB8_35:
        sub edx, r13d
        mov rax, rsi
        mov ecx, edx
        sar rax, cl
        mov ecx, r13d
        lea r8, [ijg_jdhuff_bmask]
        mov ecx, dword[r8 + 4*rcx]
        and eax, ecx
        dec r13d
        xor edi, edi
        cmp eax, dword[r8 + 4*r13]
        jg ijg_jdhuff_LBB8_37
        mov edi, ecx
ijg_jdhuff_LBB8_37:
        add r15d, ebx
        sub eax, edi
        movsxd rcx, r15d
        mov rdi, qword[rbp - 168]
        movsxd rcx, dword[rdi + 4*rcx]
        mov rdi, qword[rbp - 120]
        mov word[rdi + 2*rcx], ax
        jmp ijg_jdhuff_LBB8_40
ijg_jdhuff_LBB8_38:
        cmp r15d, 15
        jne ijg_jdhuff_LBB8_62
        add ebx, 15
        mov r15d, ebx
ijg_jdhuff_LBB8_40:
        inc r15d
        mov ebx, r15d
        lea r15, [rbp - 80]
        jmp ijg_jdhuff_LBB8_23
ijg_jdhuff_LBB8_62:
        mov rcx, qword[rbp - 88]
        inc rcx
        mov rbx, qword[rbp - 104]
        mov r14, qword[rbp - 112]
        mov r15, qword[rbp - 160]
        jmp ijg_jdhuff_LBB8_6
ijg_jdhuff_LBB8_3:
        xor r13d, r13d
ijg_jdhuff_LBB8_66:
        mov eax, r13d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdhuff_LBB8_63:
        mov rax, qword[rbp - 80]
        mov rcx, qword[r14 + 40]
        mov qword[rcx], rax
        mov rax, qword[rbp - 72]
        mov qword[rcx + 8], rax
        mov qword[rbx + 24], rsi
        mov dword[rbx + 32], edx
        mov eax, dword[rbp - 128]
        mov rcx, qword[rbp - 152]
        mov dword[rcx + 16], eax
        movaps xmm0, dqword[rbp - 144]
        movups dqword[rcx], xmm0
        jmp ijg_jdhuff_LBB8_64
ijg_jdhuff_decode_mcu:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov r15, rsi
        mov r14, rdi
        mov rbx, qword[rdi + 624]
        cmp dword[rdi + 372], 0
        je ijg_jdhuff_LBB9_4
        cmp dword[rbx + 64], 0
        jne ijg_jdhuff_LBB9_4
        mov rdi, r14
        call ijg_jdhuff_process_restart
        test eax, eax
        je ijg_jdhuff_LBB9_3
ijg_jdhuff_LBB9_4:
        cmp dword[rbx + 60], 0
        je ijg_jdhuff_LBB9_5
ijg_jdhuff_LBB9_64:
        push 1
        pop r13
        cmp dword[r14 + 372], 0
        je ijg_jdhuff_LBB9_66
        dec dword[rbx + 64]
        jmp ijg_jdhuff_LBB9_66
ijg_jdhuff_LBB9_5:
        lea rdx, [rbp - 80]
        mov qword[rdx + 32], r14
        mov rax, qword[r14 + 40]
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        mov rax, qword[rax + 8]
        mov qword[rdx + 8], rax
        mov rsi, qword[rbx + 24]
        mov edx, dword[rbx + 32]
        lea rax, [rbx + 40]
        mov qword[rbp - 152], rax
        mov eax, dword[rbx + 56]
        mov dword[rbp - 128], eax
        movups xmm0, dqword[rbx + 40]
        movaps dqword[rbp - 144], xmm0
        xor ecx, ecx
        mov qword[rbp - 96], rbx
        mov qword[rbp - 104], r14
        mov qword[rbp - 160], r15
ijg_jdhuff_LBB9_6:
        movsxd rax, dword[r14 + 496]
        cmp rcx, rax
        jge ijg_jdhuff_LBB9_63
        mov rax, qword[r15 + 8*rcx]
        mov qword[rbp - 112], rax
        mov qword[rbp - 88], rcx
        mov r12, qword[rbx + 8*rcx + 176]
        cmp edx, 7
        jg ijg_jdhuff_LBB9_8
        xor r13d, r13d
        lea r15, [rbp - 80]
        mov rdi, r15
        xor ecx, ecx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB9_66
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
        push 1
        pop r8
        cmp edx, 8
        mov rbx, qword[rbp - 96]
        jge ijg_jdhuff_LBB9_11
        jmp ijg_jdhuff_LBB9_13
ijg_jdhuff_LBB9_8:
        lea r15, [rbp - 80]
ijg_jdhuff_LBB9_11:
        lea ecx, [rdx - 8]
        mov rax, rsi
        sar rax, cl
        movzx eax, al
        mov ecx, eax
        mov ecx, dword[r12 + 4*rcx + 288]
        test ecx, ecx
        je ijg_jdhuff_LBB9_12
        sub edx, ecx
        movzx r13d, byte[r12 + rax + 1312]
        jmp ijg_jdhuff_LBB9_15
ijg_jdhuff_LBB9_12:
        push 9
        pop r8
ijg_jdhuff_LBB9_13:
        mov rdi, r15
        mov rcx, r12
        call ijg_jdhuff_jpeg_huff_decode
        test eax, eax
        js ijg_jdhuff_LBB9_3
        mov r13d, eax
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB9_15:
        mov rax, qword[rbp - 88]
        mov r12, qword[rbx + 8*rax + 256]
        mov r14d, dword[rbx + 4*rax + 336]
        test r14d, r14d
        je ijg_jdhuff_LBB9_41
        test r13d, r13d
        je ijg_jdhuff_LBB9_17
        cmp edx, r13d
        jge ijg_jdhuff_LBB9_21
        mov rdi, r15
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB9_3
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB9_21:
        sub edx, r13d
        mov rax, rsi
        mov ecx, edx
        sar rax, cl
        mov ecx, r13d
        lea rdi, [ijg_jdhuff_bmask]
        mov ecx, dword[rdi + 4*rcx]
        and eax, ecx
        dec r13d
        cmp eax, dword[rdi + 4*r13]
        mov edi, 0
        cmovg ecx, edi
        sub eax, ecx
        jmp ijg_jdhuff_LBB9_22
ijg_jdhuff_LBB9_41:
        test r13d, r13d
        je ijg_jdhuff_LBB9_46
        cmp edx, r13d
        jge ijg_jdhuff_LBB9_45
        mov rdi, r15
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB9_3
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB9_45:
        sub edx, r13d
ijg_jdhuff_LBB9_46:
        push 1
        pop rax
        mov ebx, eax
ijg_jdhuff_LBB9_47:
        cmp ebx, 63
        jg ijg_jdhuff_LBB9_62
        cmp edx, 7
        jg ijg_jdhuff_LBB9_51
        xor r13d, r13d
        mov rdi, r15
        xor ecx, ecx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB9_66
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
        push 1
        pop r8
        cmp edx, 8
        jl ijg_jdhuff_LBB9_53
ijg_jdhuff_LBB9_51:
        lea ecx, [rdx - 8]
        mov rax, rsi
        sar rax, cl
        movzx eax, al
        mov ecx, eax
        mov ecx, dword[r12 + 4*rcx + 288]
        test ecx, ecx
        je ijg_jdhuff_LBB9_52
        sub edx, ecx
        movzx r13d, byte[r12 + rax + 1312]
        jmp ijg_jdhuff_LBB9_55
ijg_jdhuff_LBB9_52:
        push 9
        pop r8
ijg_jdhuff_LBB9_53:
        mov rdi, r15
        mov rcx, r12
        call ijg_jdhuff_jpeg_huff_decode
        test eax, eax
        js ijg_jdhuff_LBB9_3
        mov r13d, eax
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB9_55:
        mov r14d, r13d
        shr r14d, 4
        and r13d, 15
        je ijg_jdhuff_LBB9_60
        cmp edx, r13d
        jge ijg_jdhuff_LBB9_59
        mov rdi, r15
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB9_3
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB9_59:
        sub edx, r13d
        jmp ijg_jdhuff_LBB9_61
ijg_jdhuff_LBB9_60:
        cmp r14d, 15
        jne ijg_jdhuff_LBB9_62
ijg_jdhuff_LBB9_61:
        add ebx, r14d
        inc ebx
        jmp ijg_jdhuff_LBB9_47
ijg_jdhuff_LBB9_17:
        xor eax, eax
ijg_jdhuff_LBB9_22:
        mov rcx, qword[rbp - 104]
        mov rdi, qword[rbp - 88]
        movsxd rcx, dword[rcx + 4*rdi + 500]
        add eax, dword[rbp + 4*rcx - 140]
        mov dword[rbp + 4*rcx - 140], eax
        mov rcx, qword[rbp - 112]
        mov word[rcx], ax
        push 1
        pop rax
        mov ebx, eax
ijg_jdhuff_LBB9_23:
        cmp ebx, r14d
        jge ijg_jdhuff_LBB9_47
        cmp edx, 7
        jg ijg_jdhuff_LBB9_27
        xor r13d, r13d
        mov rdi, r15
        xor ecx, ecx
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB9_66
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
        push 1
        pop r8
        cmp edx, 8
        jl ijg_jdhuff_LBB9_29
ijg_jdhuff_LBB9_27:
        lea ecx, [rdx - 8]
        mov rax, rsi
        sar rax, cl
        movzx eax, al
        mov ecx, eax
        mov ecx, dword[r12 + 4*rcx + 288]
        test ecx, ecx
        je ijg_jdhuff_LBB9_28
        sub edx, ecx
        movzx r13d, byte[r12 + rax + 1312]
        jmp ijg_jdhuff_LBB9_31
ijg_jdhuff_LBB9_28:
        push 9
        pop r8
ijg_jdhuff_LBB9_29:
        mov rdi, r15
        mov rcx, r12
        call ijg_jdhuff_jpeg_huff_decode
        test eax, eax
        js ijg_jdhuff_LBB9_3
        mov r13d, eax
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB9_31:
        mov r15d, r13d
        shr r15d, 4
        and r13d, 15
        je ijg_jdhuff_LBB9_38
        cmp edx, r13d
        jge ijg_jdhuff_LBB9_35
        lea rdi, [rbp - 80]
        mov ecx, r13d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB9_3
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 56]
ijg_jdhuff_LBB9_35:
        sub edx, r13d
        mov rax, rsi
        mov ecx, edx
        sar rax, cl
        mov ecx, r13d
        lea r8, [ijg_jdhuff_bmask]
        mov ecx, dword[r8 + 4*rcx]
        and eax, ecx
        dec r13d
        xor edi, edi
        cmp eax, dword[r8 + 4*r13]
        jg ijg_jdhuff_LBB9_37
        mov edi, ecx
ijg_jdhuff_LBB9_37:
        add r15d, ebx
        sub eax, edi
        movsxd rcx, r15d
        lea rdi, [jpeg_natural_order]
        movsxd rcx, dword[rdi + 4*rcx]
        mov rdi, qword[rbp - 112]
        mov word[rdi + 2*rcx], ax
        jmp ijg_jdhuff_LBB9_40
ijg_jdhuff_LBB9_38:
        cmp r15d, 15
        jne ijg_jdhuff_LBB9_62
        add ebx, 15
        mov r15d, ebx
ijg_jdhuff_LBB9_40:
        inc r15d
        mov ebx, r15d
        lea r15, [rbp - 80]
        jmp ijg_jdhuff_LBB9_23
ijg_jdhuff_LBB9_62:
        mov rcx, qword[rbp - 88]
        inc rcx
        mov rbx, qword[rbp - 96]
        mov r14, qword[rbp - 104]
        mov r15, qword[rbp - 160]
        jmp ijg_jdhuff_LBB9_6
ijg_jdhuff_LBB9_3:
        xor r13d, r13d
ijg_jdhuff_LBB9_66:
        mov eax, r13d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdhuff_LBB9_63:
        mov rax, qword[rbp - 80]
        mov rcx, qword[r14 + 40]
        mov qword[rcx], rax
        mov rax, qword[rbp - 72]
        mov qword[rcx + 8], rax
        mov qword[rbx + 24], rsi
        mov dword[rbx + 32], edx
        mov eax, dword[rbp - 128]
        mov rcx, qword[rbp - 152]
        mov dword[rcx + 16], eax
        movaps xmm0, dqword[rbp - 144]
        movups dqword[rcx], xmm0
        jmp ijg_jdhuff_LBB9_64
ijg_jdhuff_process_restart:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14, qword[rdi + 624]
        call ijg_jdhuff_finish_pass_huff
        mov rax, qword[rbx + 616]
        mov rdi, rbx
        call qword[rax + 16]
        test eax, eax
        je ijg_jdhuff_LBB10_1
        xor eax, eax
ijg_jdhuff_LBB10_3:
        movsxd rcx, dword[rbx + 448]
        cmp rax, rcx
        jge ijg_jdhuff_LBB10_5
        and dword[r14 + 4*rax + 44], 0
        inc rax
        jmp ijg_jdhuff_LBB10_3
ijg_jdhuff_LBB10_5:
        and dword[r14 + 40], 0
        mov eax, dword[rbx + 372]
        mov dword[r14 + 64], eax
        push 1
        pop rax
        cmp dword[rbx + 572], 0
        jne ijg_jdhuff_LBB10_7
        and dword[r14 + 60], 0
        jmp ijg_jdhuff_LBB10_7
ijg_jdhuff_LBB10_1:
        xor eax, eax
ijg_jdhuff_LBB10_7:
        pop rbx
        pop r14
        pop rbp
        ret
ijg_jdhuff_jpeg_fill_bit_buffer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 52], ecx
        mov r15d, edx
        mov qword[rbp - 48], rsi
        mov r14, rdi
        mov r13, qword[rdi]
        mov rbx, qword[rdi + 8]
        mov r12, qword[rdi + 32]
        cmp dword[r12 + 572], 0
        je ijg_jdhuff_LBB11_1
        jmp ijg_jdhuff_LBB11_14
ijg_jdhuff_LBB11_20:
        mov eax, 255
ijg_jdhuff_LBB11_21:
        mov rcx, qword[rbp - 48]
        shl rcx, 8
        or rcx, rax
        mov qword[rbp - 48], rcx
        add r15d, 8
ijg_jdhuff_LBB11_1:
        cmp r15d, 24
        jg ijg_jdhuff_LBB11_2
        test rbx, rbx
        jne ijg_jdhuff_LBB11_7
        mov rax, qword[r12 + 40]
        mov rdi, r12
        call qword[rax + 24]
        test eax, eax
        je ijg_jdhuff_LBB11_5
        mov rax, qword[r12 + 40]
        mov r13, qword[rax]
        mov rbx, qword[rax + 8]
ijg_jdhuff_LBB11_7:
        dec rbx
        movzx eax, byte[r13]
        inc r13
        cmp rax, 255
        jne ijg_jdhuff_LBB11_21
ijg_jdhuff_LBB11_8:
        test rbx, rbx
        jne ijg_jdhuff_LBB11_11
        mov rax, qword[r12 + 40]
        mov rdi, r12
        call qword[rax + 24]
        test eax, eax
        je ijg_jdhuff_LBB11_5
        mov rax, qword[r12 + 40]
        mov r13, qword[rax]
        mov rbx, qword[rax + 8]
ijg_jdhuff_LBB11_11:
        dec rbx
        movzx eax, byte[r13]
        inc r13
        cmp eax, 255
        je ijg_jdhuff_LBB11_8
        test eax, eax
        je ijg_jdhuff_LBB11_20
        mov dword[r12 + 572], eax
ijg_jdhuff_LBB11_14:
        cmp dword[rbp - 52], r15d
        jle ijg_jdhuff_LBB11_2
        mov rax, qword[r12 + 624]
        cmp dword[rax + 60], 0
        jne ijg_jdhuff_LBB11_17
        mov rax, qword[r12]
        mov dword[rax + 40], 120
        push -1
        pop rsi
        mov rdi, r12
        call qword[rax + 8]
        mov rax, qword[r12 + 624]
        mov dword[rax + 60], 1
ijg_jdhuff_LBB11_17:
        mov cl, 25
        sub cl, r15b
        mov rax, qword[rbp - 48]
        shl rax, cl
        push 25
        pop r15
        jmp ijg_jdhuff_LBB11_18
ijg_jdhuff_LBB11_2:
        mov rax, qword[rbp - 48]
ijg_jdhuff_LBB11_18:
        mov qword[r14], r13
        mov qword[r14 + 8], rbx
        mov qword[r14 + 16], rax
        mov dword[r14 + 24], r15d
        push 1
        pop rax
ijg_jdhuff_LBB11_19:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdhuff_LBB11_5:
        xor eax, eax
        jmp ijg_jdhuff_LBB11_19
ijg_jdhuff_jpeg_huff_decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, r8d
        mov rbx, rcx
        mov r15, rdi
        push -1
        pop r14
        cmp edx, r8d
        jge ijg_jdhuff_LBB12_3
        mov rdi, r15
        mov ecx, r12d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB12_13
        mov rsi, qword[r15 + 16]
        mov edx, dword[r15 + 24]
ijg_jdhuff_LBB12_3:
        sub edx, r12d
        mov rax, rsi
        mov ecx, edx
        sar rax, cl
        mov r13d, r12d
        lea rcx, [ijg_jdhuff_bmask]
        and eax, dword[rcx + 4*r13]
        movsxd r14, eax
        push 1
        pop r12
ijg_jdhuff_LBB12_4:
        cmp r14, qword[rbx + 8*r13]
        jle ijg_jdhuff_LBB12_10
        test edx, edx
        jg ijg_jdhuff_LBB12_9
        mov rdi, r15
        mov ecx, r12d
        call ijg_jdhuff_jpeg_fill_bit_buffer
        test eax, eax
        je ijg_jdhuff_LBB12_7
        mov rsi, qword[r15 + 16]
        mov edx, dword[r15 + 24]
ijg_jdhuff_LBB12_9:
        add r14, r14
        dec edx
        xor eax, eax
        bt rsi, rdx
        setb al
        or r14, rax
        inc r13
        jmp ijg_jdhuff_LBB12_4
ijg_jdhuff_LBB12_10:
        mov qword[r15 + 16], rsi
        mov dword[r15 + 24], edx
        cmp r13, 17
        jb ijg_jdhuff_LBB12_12
        mov rdi, qword[r15 + 32]
        mov rax, qword[rdi]
        mov dword[rax + 40], 121
        push -1
        pop rsi
        call qword[rax + 8]
        xor r14d, r14d
        jmp ijg_jdhuff_LBB12_13
ijg_jdhuff_LBB12_12:
        mov rax, qword[rbx + 280]
        add r14d, dword[rbx + 8*r13 + 144]
        movsxd rcx, r14d
        movzx r14d, byte[rax + rcx + 17]
        jmp ijg_jdhuff_LBB12_13
ijg_jdhuff_LBB12_7:
        push -1
        pop r14
ijg_jdhuff_LBB12_13:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
ijg_jdhuff_jpeg_zigzag_order2:
        dd 0
        dd 1
        dd 2
        dd 3
        align 16
ijg_jdhuff_jpeg_zigzag_order3:
        dd 0
        dd 1
        dd 5
        dd 2
        dd 4
        dd 6
        dd 3
        dd 7
        dd 8
        align 16
ijg_jdhuff_jpeg_zigzag_order4:
        dd 0
        dd 1
        dd 5
        dd 6
        dd 2
        dd 4
        dd 7
        dd 12
        dd 3
        dd 8
        dd 11
        dd 13
        dd 9
        dd 10
        dd 14
        dd 15
        align 16
ijg_jdhuff_jpeg_zigzag_order5:
        dd 0
        dd 1
        dd 5
        dd 6
        dd 14
        dd 2
        dd 4
        dd 7
        dd 13
        dd 15
        dd 3
        dd 8
        dd 12
        dd 16
        dd 21
        dd 9
        dd 11
        dd 17
        dd 20
        dd 22
        dd 10
        dd 18
        dd 19
        dd 23
        dd 24
        align 16
ijg_jdhuff_jpeg_zigzag_order6:
        dd 0
        dd 1
        dd 5
        dd 6
        dd 14
        dd 15
        dd 2
        dd 4
        dd 7
        dd 13
        dd 16
        dd 25
        dd 3
        dd 8
        dd 12
        dd 17
        dd 24
        dd 26
        dd 9
        dd 11
        dd 18
        dd 23
        dd 27
        dd 32
        dd 10
        dd 19
        dd 22
        dd 28
        dd 31
        dd 33
        dd 20
        dd 21
        dd 29
        dd 30
        dd 34
        dd 35
        align 16
ijg_jdhuff_jpeg_zigzag_order7:
        dd 0
        dd 1
        dd 5
        dd 6
        dd 14
        dd 15
        dd 27
        dd 2
        dd 4
        dd 7
        dd 13
        dd 16
        dd 26
        dd 28
        dd 3
        dd 8
        dd 12
        dd 17
        dd 25
        dd 29
        dd 38
        dd 9
        dd 11
        dd 18
        dd 24
        dd 30
        dd 37
        dd 39
        dd 10
        dd 19
        dd 23
        dd 31
        dd 36
        dd 40
        dd 45
        dd 20
        dd 22
        dd 32
        dd 35
        dd 41
        dd 44
        dd 46
        dd 21
        dd 33
        dd 34
        dd 42
        dd 43
        dd 47
        dd 48
        align 16
ijg_jdhuff_jpeg_zigzag_order:
        dd 0
        dd 1
        dd 5
        dd 6
        dd 14
        dd 15
        dd 27
        dd 28
        dd 2
        dd 4
        dd 7
        dd 13
        dd 16
        dd 26
        dd 29
        dd 42
        dd 3
        dd 8
        dd 12
        dd 17
        dd 25
        dd 30
        dd 41
        dd 43
        dd 9
        dd 11
        dd 18
        dd 24
        dd 31
        dd 40
        dd 44
        dd 53
        dd 10
        dd 19
        dd 23
        dd 32
        dd 39
        dd 45
        dd 52
        dd 54
        dd 20
        dd 22
        dd 33
        dd 38
        dd 46
        dd 51
        dd 55
        dd 60
        dd 21
        dd 34
        dd 37
        dd 47
        dd 50
        dd 56
        dd 59
        dd 61
        dd 35
        dd 36
        dd 48
        dd 49
        dd 57
        dd 58
        dd 62
        dd 63
        align 16
ijg_jdhuff_bmask:
        dd 0
        dd 1
        dd 3
        dd 7
        dd 15
        dd 31
        dd 63
        dd 127
        dd 255
        dd 511
        dd 1023
        dd 2047
        dd 4095
        dd 8191
        dd 16383
        dd 32767
; Generated native x86-64 assembly.
jpeg_core_output_dimensions:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 48]
        mov qword[rdi + 136], rax
        pop rbp
        ret
jinit_input_controller:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        push 48
        pop rdx
        xor esi, esi
        call qword[rax]
        mov qword[rbx + 608], rax
        lea rcx, [ijg_jdinput_consume_markers]
        mov qword[rax], rcx
        lea rcx, [ijg_jdinput_reset_input_controller]
        mov qword[rax + 8], rcx
        lea rcx, [ijg_jdinput_start_input_pass]
        mov qword[rax + 16], rcx
        lea rcx, [ijg_jdinput_finish_input_pass]
        mov qword[rax + 24], rcx
        and qword[rax + 32], 0
        mov dword[rax + 40], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
ijg_jdinput_consume_markers:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, qword[rdi + 608]
        cmp dword[r15 + 36], 0
        je ijg_jdinput_LBB2_4
        push 2
ijg_jdinput_LBB2_2:
        pop r14
ijg_jdinput_LBB2_3:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdinput_LBB2_4:
        mov rbx, rdi
        push 1
        pop r12
ijg_jdinput_LBB2_5:
        mov rax, qword[rbx + 616]
        mov rdi, rbx
        call qword[rax + 8]
        cmp eax, 1
        jne ijg_jdinput_LBB2_70
        mov eax, dword[r15 + 40]
        test eax, eax
        je ijg_jdinput_LBB2_30
        cmp eax, 1
        jne ijg_jdinput_LBB2_33
        cmp dword[rbx + 52], 65500
        ja ijg_jdinput_LBB2_10
        cmp dword[rbx + 48], 65501
        jb ijg_jdinput_LBB2_11
ijg_jdinput_LBB2_10:
        mov rax, qword[rbx]
        mov rcx, 281320357888042
        mov qword[rax + 40], rcx
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdinput_LBB2_11:
        mov eax, dword[rbx + 296]
        lea ecx, [rax - 13]
        cmp ecx, -6
        ja ijg_jdinput_LBB2_13
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 16
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdinput_LBB2_13:
        mov eax, dword[rbx + 56]
        cmp eax, 11
        jl ijg_jdinput_LBB2_15
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 27
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov dword[rax + 48], 10
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdinput_LBB2_15:
        mov rax, 4294967297
        mov qword[rbx + 416], rax
        mov r14, qword[rbx + 304]
        add r14, 12
        xor r13d, r13d
        mov eax, r12d
        mov ecx, r12d
ijg_jdinput_LBB2_16:
        cmp r13d, dword[rbx + 56]
        jge ijg_jdinput_LBB2_21
        mov edx, dword[r14 - 4]
        lea esi, [rdx - 5]
        cmp esi, -4
        jb ijg_jdinput_LBB2_19
        mov esi, dword[r14]
        lea edi, [rsi - 5]
        cmp edi, -5
        ja ijg_jdinput_LBB2_20
ijg_jdinput_LBB2_19:
        mov rax, qword[rbx]
        mov dword[rax + 40], 19
        mov rdi, rbx
        call qword[rax]
        mov ecx, dword[rbx + 416]
        mov eax, dword[rbx + 420]
        mov edx, dword[r14 - 4]
        mov esi, dword[r14]
ijg_jdinput_LBB2_20:
        cmp ecx, edx
        cmovg edx, ecx
        mov dword[rbx + 416], edx
        cmp eax, esi
        cmovg esi, eax
        mov dword[rbx + 420], esi
        inc r13d
        add r14, 96
        mov eax, esi
        mov ecx, edx
        jmp ijg_jdinput_LBB2_16
ijg_jdinput_LBB2_21:
        cmp dword[rbx + 312], 0
        je ijg_jdinput_LBB2_36
ijg_jdinput_LBB2_22:
        mov dword[rbx + 556], 8
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 63
        push 8
ijg_jdinput_LBB2_23:
        pop rax
ijg_jdinput_LBB2_24:
        mov dword[rbx + 424], eax
        mov dword[rbx + 428], eax
        mov r14, qword[rbx + 304]
        add r14, 8
        xor r13d, r13d
ijg_jdinput_LBB2_25:
        cmp r13d, dword[rbx + 56]
        jge ijg_jdinput_LBB2_27
        movsxd rax, dword[rbx + 556]
        mov dword[r14 + 28], eax
        mov dword[r14 + 32], eax
        mov ecx, dword[rbx + 48]
        movsxd rdi, dword[r14]
        imul rdi, rcx
        movsxd rsi, dword[rbx + 416]
        imul rsi, rax
        call jdiv_round_up
        mov dword[r14 + 20], eax
        mov eax, dword[rbx + 52]
        movsxd rdi, dword[r14 + 4]
        imul rdi, rax
        movsxd rax, dword[rbx + 420]
        movsxd rsi, dword[rbx + 556]
        imul rsi, rax
        call jdiv_round_up
        mov dword[r14 + 24], eax
        mov eax, dword[rbx + 48]
        movsxd rdi, dword[r14]
        imul rdi, rax
        movsxd rsi, dword[rbx + 416]
        call jdiv_round_up
        mov dword[r14 + 36], eax
        mov eax, dword[rbx + 52]
        movsxd rdi, dword[r14 + 4]
        imul rdi, rax
        movsxd rsi, dword[rbx + 420]
        call jdiv_round_up
        mov dword[r14 + 40], eax
        mov dword[r14 + 44], 1
        and qword[r14 + 72], 0
        inc r13d
        add r14, 96
        jmp ijg_jdinput_LBB2_25
ijg_jdinput_LBB2_27:
        mov edi, dword[rbx + 52]
        movsxd rax, dword[rbx + 420]
        movsxd rsi, dword[rbx + 556]
        imul rsi, rax
        call jdiv_round_up
        mov dword[rbx + 432], eax
        mov eax, dword[rbx + 448]
        mov ecx, r12d
        cmp eax, dword[rbx + 56]
        jl ijg_jdinput_LBB2_29
        xor ecx, ecx
        cmp dword[rbx + 316], 0
        setne cl
ijg_jdinput_LBB2_29:
        mov rdx, qword[rbx + 608]
        mov dword[rdx + 32], ecx
        jmp ijg_jdinput_LBB2_34
ijg_jdinput_LBB2_30:
        cmp dword[r15 + 32], 0
        jne ijg_jdinput_LBB2_32
        mov rax, qword[rbx]
        mov dword[rax + 40], 36
        mov rdi, rbx
        call qword[rax]
ijg_jdinput_LBB2_32:
        cmp dword[rbx + 448], 0
        je ijg_jdinput_LBB2_5
        jmp ijg_jdinput_LBB2_78
ijg_jdinput_LBB2_33:
        mov eax, dword[rbx + 448]
ijg_jdinput_LBB2_34:
        test eax, eax
        jne ijg_jdinput_LBB2_74
        mov dword[r15 + 40], 2
        jmp ijg_jdinput_LBB2_5
ijg_jdinput_LBB2_36:
        cmp dword[rbx + 316], 0
        je ijg_jdinput_LBB2_38
        cmp dword[rbx + 448], 0
        jne ijg_jdinput_LBB2_22
ijg_jdinput_LBB2_38:
        mov eax, dword[rbx + 544]
        cmp eax, 255
        je ijg_jdinput_LBB2_61
        cmp eax, 3
        je ijg_jdinput_LBB2_55
        cmp eax, 8
        je ijg_jdinput_LBB2_67
        cmp eax, 15
        je ijg_jdinput_LBB2_58
        cmp eax, 24
        je ijg_jdinput_LBB2_56
        cmp eax, 35
        je ijg_jdinput_LBB2_57
        cmp eax, 48
        je ijg_jdinput_LBB2_68
        cmp eax, 63
        je ijg_jdinput_LBB2_22
        cmp eax, 80
        je ijg_jdinput_LBB2_60
        cmp eax, 99
        je ijg_jdinput_LBB2_66
        cmp eax, 120
        je ijg_jdinput_LBB2_64
        cmp eax, 143
        je ijg_jdinput_LBB2_65
        cmp eax, 168
        je ijg_jdinput_LBB2_63
        cmp eax, 195
        je ijg_jdinput_LBB2_59
        cmp eax, 224
        je ijg_jdinput_LBB2_62
        test eax, eax
        jne ijg_jdinput_LBB2_69
        mov dword[rbx + 556], 1
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        and dword[rbx + 568], 0
        mov eax, r12d
        jmp ijg_jdinput_LBB2_24
ijg_jdinput_LBB2_55:
        mov dword[rbx + 556], 2
        lea rax, [jpeg_natural_order2]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 3
        push 2
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_56:
        mov dword[rbx + 556], 5
        lea rax, [jpeg_natural_order5]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 24
        push 5
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_57:
        mov dword[rbx + 556], 6
        lea rax, [jpeg_natural_order6]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 35
        push 6
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_58:
        mov dword[rbx + 556], 4
        lea rax, [jpeg_natural_order4]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 15
        push 4
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_59:
        mov dword[rbx + 556], 14
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 63
        push 14
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_60:
        mov dword[rbx + 556], 9
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 63
        push 9
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_61:
        mov dword[rbx + 556], 16
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 63
        push 16
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_62:
        mov dword[rbx + 556], 15
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 63
        push 15
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_63:
        mov dword[rbx + 556], 13
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 63
        push 13
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_64:
        mov dword[rbx + 556], 11
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 63
        push 11
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_65:
        mov dword[rbx + 556], 12
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 63
        push 12
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_66:
        mov dword[rbx + 556], 10
        lea rax, [jpeg_natural_order]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 63
        push 10
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_67:
        mov dword[rbx + 556], 3
        lea rax, [jpeg_natural_order3]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 8
        push 3
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_68:
        mov dword[rbx + 556], 7
        lea rax, [jpeg_natural_order7]
        mov qword[rbx + 560], rax
        mov dword[rbx + 568], 48
        push 7
        jmp ijg_jdinput_LBB2_23
ijg_jdinput_LBB2_69:
        mov rax, qword[rbx]
        mov dword[rax + 40], 17
        mov ecx, dword[rbx + 540]
        mov dword[rax + 44], ecx
        mov eax, dword[rbx + 544]
        mov rcx, qword[rbx]
        mov dword[rcx + 48], eax
        mov eax, dword[rbx + 548]
        mov rcx, qword[rbx]
        mov dword[rcx + 52], eax
        mov eax, dword[rbx + 552]
        mov rcx, qword[rbx]
        mov dword[rcx + 56], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
        mov eax, dword[rbx + 556]
        jmp ijg_jdinput_LBB2_24
ijg_jdinput_LBB2_70:
        mov r14d, eax
        cmp eax, 2
        jne ijg_jdinput_LBB2_3
        mov dword[r15 + 36], 1
        cmp dword[r15 + 40], 0
        je ijg_jdinput_LBB2_76
        mov rax, qword[rbx + 616]
        push 2
        pop r14
        cmp dword[rax + 28], 0
        je ijg_jdinput_LBB2_3
        mov rax, qword[rbx]
        mov dword[rax + 40], 62
        mov rdi, rbx
        call qword[rax]
        jmp ijg_jdinput_LBB2_3
ijg_jdinput_LBB2_74:
        and dword[r15 + 40], 0
        jmp ijg_jdinput_LBB2_75
ijg_jdinput_LBB2_76:
        mov eax, dword[rbx + 172]
        push 2
        pop r14
        cmp dword[rbx + 180], eax
        jle ijg_jdinput_LBB2_3
        mov dword[rbx + 180], eax
        jmp ijg_jdinput_LBB2_3
ijg_jdinput_LBB2_78:
        mov rdi, rbx
        call ijg_jdinput_start_input_pass
ijg_jdinput_LBB2_75:
        push 1
        jmp ijg_jdinput_LBB2_2
ijg_jdinput_reset_input_controller:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 608]
        lea rcx, [ijg_jdinput_consume_markers]
        mov qword[rax], rcx
        and qword[rax + 32], 0
        mov dword[rax + 40], 1
        mov rax, qword[rdi]
        call qword[rax + 32]
        mov rax, qword[rbx + 616]
        mov rdi, rbx
        call qword[rax]
        and qword[rbx + 192], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
ijg_jdinput_start_input_pass:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 448]
        cmp eax, 1
        jne ijg_jdinput_LBB4_10
        push 1
        pop rcx
        mov rsi, qword[rbx + 456]
        mov eax, dword[rsi + 32]
        mov rdx, qword[rsi + 28]
        mov qword[rbx + 488], rdx
        mov rdx, 4294967297
        mov qword[rsi + 56], rdx
        mov dword[rsi + 64], ecx
        mov edi, dword[rsi + 12]
        mov edx, dword[rsi + 36]
        mov dword[rsi + 68], edx
        mov dword[rsi + 72], ecx
        xor edx, edx
        div edi
        test edx, edx
        cmove edx, edi
        mov dword[rsi + 76], edx
        mov qword[rbx + 496], 1
ijg_jdinput_LBB4_2:
        xor r12d, r12d
ijg_jdinput_LBB4_3:
        movsxd rax, ecx
        cmp r12, rax
        jge ijg_jdinput_LBB4_19
        mov r13, qword[rbx + 8*r12 + 456]
        cmp qword[r13 + 80], 0
        jne ijg_jdinput_LBB4_9
        mov r15d, dword[r13 + 16]
        cmp r15, 3
        ja ijg_jdinput_LBB4_7
        cmp qword[rbx + 8*r15 + 200], 0
        jne ijg_jdinput_LBB4_8
ijg_jdinput_LBB4_7:
        mov rax, qword[rbx]
        mov dword[rax + 40], 54
        mov dword[rax + 44], r15d
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdinput_LBB4_8:
        movsxd r14, r15d
        mov rax, qword[rbx + 8]
        mov edx, 132
        mov rdi, rbx
        push 1
        pop rsi
        call qword[rax]
        mov r15, rax
        mov rsi, qword[rbx + 8*r14 + 200]
        mov edx, 132
        mov rdi, rax
        call memcpy
        mov qword[r13 + 80], r15
        mov ecx, dword[rbx + 448]
ijg_jdinput_LBB4_9:
        inc r12
        jmp ijg_jdinput_LBB4_3
ijg_jdinput_LBB4_19:
        mov rax, qword[rbx + 624]
        mov rdi, rbx
        call qword[rax]
        mov rax, qword[rbx + 592]
        mov rdi, rbx
        call qword[rax]
        mov rax, qword[rbx + 592]
        mov rcx, qword[rbx + 608]
        mov rax, qword[rax + 8]
        mov qword[rcx], rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdinput_LBB4_10:
        lea ecx, [rax - 5]
        cmp ecx, -5
        ja ijg_jdinput_LBB4_12
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 27
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov dword[rax + 48], 4
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdinput_LBB4_12:
        mov edi, dword[rbx + 48]
        movsxd rax, dword[rbx + 416]
        movsxd rsi, dword[rbx + 556]
        imul rsi, rax
        call jdiv_round_up
        mov dword[rbx + 488], eax
        mov edi, dword[rbx + 52]
        movsxd rax, dword[rbx + 420]
        movsxd rsi, dword[rbx + 556]
        imul rsi, rax
        call jdiv_round_up
        mov dword[rbx + 492], eax
        and dword[rbx + 496], 0
        xor r14d, r14d
ijg_jdinput_LBB4_13:
        movsxd rcx, dword[rbx + 448]
        cmp r14, rcx
        jge ijg_jdinput_LBB4_2
        mov rcx, qword[rbx + 8*r14 + 456]
        mov esi, dword[rcx + 8]
        mov edi, dword[rcx + 12]
        mov dword[rcx + 56], esi
        mov dword[rcx + 60], edi
        mov r15d, edi
        imul r15d, esi
        mov dword[rcx + 64], r15d
        mov eax, dword[rcx + 36]
        imul eax, esi
        mov dword[rcx + 68], eax
        mov eax, dword[rcx + 28]
        xor edx, edx
        div esi
        test edx, edx
        cmove edx, esi
        mov dword[rcx + 72], edx
        mov eax, dword[rcx + 32]
        xor edx, edx
        div edi
        test edx, edx
        cmove edx, edi
        mov dword[rcx + 76], edx
        mov eax, dword[rbx + 496]
        add eax, r15d
        cmp eax, 11
        jl ijg_jdinput_LBB4_16
        mov rax, qword[rbx]
        mov dword[rax + 40], 14
        mov rdi, rbx
        call qword[rax]
        jmp ijg_jdinput_LBB4_16
ijg_jdinput_LBB4_17:
        dec r15d
        movsxd rax, dword[rbx + 496]
        lea ecx, [rax + 1]
        mov dword[rbx + 496], ecx
        mov dword[rbx + 4*rax + 500], r14d
ijg_jdinput_LBB4_16:
        test r15d, r15d
        jg ijg_jdinput_LBB4_17
        inc r14
        jmp ijg_jdinput_LBB4_13
ijg_jdinput_finish_input_pass:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 624]
        call qword[rax + 16]
        mov rax, qword[rbx + 608]
        lea rcx, [ijg_jdinput_consume_markers]
        mov qword[rax], rcx
        add rsp, 8
        pop rbx
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_d_main_controller:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15d, esi
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop rsi
        mov edx, 144
        call qword[rax]
        mov r13, rax
        mov qword[rbx + 584], rax
        lea rax, [ijg_jdmainct_start_pass_main]
        mov qword[r13], rax
        test r15d, r15d
        je ijg_jdmainct_LBB0_2
        mov rax, qword[rbx]
        mov dword[rax + 40], 3
        mov rdi, rbx
        call qword[rax]
ijg_jdmainct_LBB0_2:
        mov rax, qword[rbx + 640]
        cmp dword[rax + 16], 0
        mov r12d, dword[rbx + 428]
        je ijg_jdmainct_LBB0_9
        mov qword[rbp - 56], r13
        cmp r12d, 1
        jg ijg_jdmainct_LBB0_5
        mov rax, qword[rbx]
        mov dword[rax + 40], 48
        mov rdi, rbx
        call qword[rax]
        mov r12d, dword[rbx + 428]
ijg_jdmainct_LBB0_5:
        mov r14, qword[rbx + 584]
        mov rax, qword[rbx + 8]
        movsxd rdx, dword[rbx + 56]
        shl rdx, 4
        push 1
        pop rsi
        mov rdi, rbx
        call qword[rax]
        mov qword[r14 + 112], rax
        movsxd rcx, dword[rbx + 56]
        lea rax, [rax + 8*rcx]
        mov qword[rbp - 64], r14
        mov qword[r14 + 120], rax
        mov r14, qword[rbx + 304]
        add r12d, 4
        mov dword[rbp - 44], r12d
        add r14, 40
        xor r13d, r13d
ijg_jdmainct_LBB0_6:
        movsxd rax, ecx
        cmp r13, rax
        jge ijg_jdmainct_LBB0_8
        mov eax, dword[r14]
        imul eax, dword[r14 - 28]
        cdq
        idiv dword[rbx + 428]
        mov r12d, eax
        mov rax, qword[rbx + 8]
        mov r15d, r12d
        imul r15d, dword[rbp - 44]
        lea ecx, [r15 + r15]
        movsxd rdx, ecx
        shl rdx, 3
        mov rdi, rbx
        push 1
        pop rsi
        call qword[rax]
        movsxd rcx, r12d
        lea rax, [rax + 8*rcx]
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rdx + 112]
        mov qword[rcx + 8*r13], rax
        movsxd rcx, r15d
        lea rax, [rax + 8*rcx]
        mov rcx, qword[rdx + 120]
        mov qword[rcx + 8*r13], rax
        inc r13
        mov ecx, dword[rbx + 56]
        add r14, 96
        jmp ijg_jdmainct_LBB0_6
ijg_jdmainct_LBB0_8:
        mov r15d, dword[rbx + 428]
        add r15d, 2
        mov r13, qword[rbp - 56]
        jmp ijg_jdmainct_LBB0_10
ijg_jdmainct_LBB0_9:
        mov r15d, r12d
        mov dword[r13 + 100], r12d
ijg_jdmainct_LBB0_10:
        mov r14, qword[rbx + 304]
        add r14, 40
        xor r12d, r12d
ijg_jdmainct_LBB0_11:
        movsxd rax, dword[rbx + 56]
        cmp r12, rax
        jge ijg_jdmainct_LBB0_13
        mov ecx, dword[r14 - 4]
        mov eax, dword[r14]
        imul eax, dword[r14 - 28]
        cdq
        idiv dword[rbx + 428]
        mov r8, qword[rbx + 8]
        imul ecx, dword[r14 - 12]
        imul eax, r15d
        mov rdi, rbx
        push 1
        pop rsi
        mov edx, ecx
        mov ecx, eax
        call qword[r8 + 16]
        mov qword[r13 + 8*r12 + 16], rax
        inc r12
        add r14, 96
        jmp ijg_jdmainct_LBB0_11
ijg_jdmainct_LBB0_13:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmainct_start_pass_main:
        test esi, esi
        je ijg_jdmainct_LBB1_1
        mov rax, qword[rdi]
        mov dword[rax + 40], 3
        jmp qword[rax]
ijg_jdmainct_LBB1_1:
        mov rcx, qword[rdi + 584]
        mov rax, qword[rdi + 640]
        cmp dword[rax + 16], 0
        je ijg_jdmainct_LBB1_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        lea rax, [ijg_jdmainct_process_data_context_main]
        mov qword[rcx + 8], rax
        mov esi, dword[rdi + 428]
        mov r8, qword[rdi + 304]
        mov eax, dword[rdi + 56]
        lea edx, [rsi + 2]
        mov dword[rbp - 48], edx
        lea edx, [rsi - 2]
        mov dword[rbp - 44], edx
        xor r11d, r11d
        test eax, eax
        cmovle eax, r11d
        mov qword[rbp - 56], rax
        xor ebx, ebx
ijg_jdmainct_LBB1_3:
        cmp rbx, qword[rbp - 56]
        je ijg_jdmainct_LBB1_14
        mov eax, dword[r8 + 40]
        imul eax, dword[r8 + 12]
        cdq
        idiv esi
        mov rdx, qword[rcx + 112]
        mov r9, qword[rcx + 120]
        mov rdx, qword[rdx + 8*rbx]
        mov r14, qword[r9 + 8*rbx]
        mov r15, qword[rcx + 8*rbx + 16]
        mov r12d, eax
        imul r12d, dword[rbp - 48]
        test r12d, r12d
        cmovle r12d, r11d
        xor r9d, r9d
ijg_jdmainct_LBB1_5:
        cmp r12, r9
        je ijg_jdmainct_LBB1_6
        mov rdi, qword[r15 + 8*r9]
        mov qword[r14 + 8*r9], rdi
        mov qword[rdx + 8*r9], rdi
        inc r9
        jmp ijg_jdmainct_LBB1_5
ijg_jdmainct_LBB1_6:
        lea r12d, [rax + rax]
        mov r9d, eax
        imul r9d, esi
        mov r10d, eax
        imul r10d, dword[rbp - 44]
        movsxd r10, r10d
        movsxd rdi, r9d
        test r12d, r12d
        cmovle r12d, r11d
        lea r13, [r15 + 8*r10]
        lea r9, [r14 + 8*r10]
        lea r14, [r14 + 8*rdi]
        lea r15, [r15 + 8*rdi]
        xor r10d, r10d
ijg_jdmainct_LBB1_7:
        cmp r12, r10
        je ijg_jdmainct_LBB1_8
        mov rdi, qword[r15 + 8*r10]
        mov qword[r9 + 8*r10], rdi
        mov rdi, qword[r13 + 8*r10]
        mov qword[r14 + 8*r10], rdi
        inc r10
        jmp ijg_jdmainct_LBB1_7
ijg_jdmainct_LBB1_8:
        movsxd rdi, eax
        test eax, eax
        cmovle eax, r11d
        shl rdi, 3
        mov r9, rdx
        sub r9, rdi
        xor r10d, r10d
ijg_jdmainct_LBB1_9:
        cmp rax, r10
        je ijg_jdmainct_LBB1_11
        mov rdi, qword[rdx]
        mov qword[r9 + 8*r10], rdi
        inc r10
        jmp ijg_jdmainct_LBB1_9
ijg_jdmainct_LBB1_11:
        inc rbx
        add r8, 96
        jmp ijg_jdmainct_LBB1_3
ijg_jdmainct_LBB1_14:
        and qword[rcx + 128], 0
        and dword[rcx + 136], 0
        and dword[rcx + 104], 0
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmainct_LBB1_12:
        lea rax, [ijg_jdmainct_process_data_simple_main]
        mov qword[rcx + 8], rax
        mov eax, dword[rcx + 100]
        mov dword[rcx + 96], eax
        ret
ijg_jdmainct_process_data_context_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r12d, ecx
        mov r14, rdx
        mov r15, rsi
        mov rbx, rdi
        mov rdi, qword[rdi + 584]
        cmp dword[rdi + 104], 0
        mov qword[rbp - 48], rdi
        jne ijg_jdmainct_LBB2_3
        mov rax, qword[rbx + 592]
        movsxd rcx, dword[rdi + 128]
        mov rsi, qword[rdi + 8*rcx + 112]
        mov rdi, rbx
        call qword[rax + 24]
        mov rdi, qword[rbp - 48]
        test eax, eax
        je ijg_jdmainct_LBB2_22
        mov dword[rdi + 104], 1
        inc dword[rdi + 136]
ijg_jdmainct_LBB2_3:
        mov eax, dword[rdi + 132]
        test eax, eax
        je ijg_jdmainct_LBB2_8
        cmp eax, 1
        je ijg_jdmainct_LBB2_18
        cmp eax, 2
        jne ijg_jdmainct_LBB2_22
        mov rax, qword[rbx + 600]
        movsxd rcx, dword[rdi + 128]
        mov rsi, qword[rdi + 8*rcx + 112]
        lea rdx, [rdi + 96]
        mov ecx, dword[rdi + 100]
        mov dword[rsp], r12d
        mov rdi, rbx
        mov r8, r15
        mov r9, r14
        call qword[rax + 8]
        mov rdi, qword[rbp - 48]
        mov eax, dword[rdi + 96]
        cmp eax, dword[rdi + 100]
        jb ijg_jdmainct_LBB2_22
        and dword[rdi + 132], 0
        cmp dword[r14], r12d
        jae ijg_jdmainct_LBB2_22
ijg_jdmainct_LBB2_8:
        mov qword[rbp - 56], r15
        mov qword[rbp - 64], r14
        and dword[rdi + 96], 0
        mov r8d, dword[rbx + 428]
        lea eax, [r8 - 1]
        mov dword[rdi + 100], eax
        mov eax, dword[rdi + 136]
        cmp eax, dword[rbx + 432]
        jne ijg_jdmainct_LBB2_17
        mov r9, qword[rbx + 584]
        mov r10, qword[rbx + 304]
        mov r11d, dword[rbx + 56]
        xor r15d, r15d
        test r11d, r11d
        cmovle r11d, r15d
        xor r14d, r14d
ijg_jdmainct_LBB2_10:
        cmp r14, r11
        je ijg_jdmainct_LBB2_17
        mov esi, dword[r10 + 40]
        mov edi, dword[r10 + 48]
        imul esi, dword[r10 + 12]
        mov eax, esi
        cdq
        idiv r8d
        mov ecx, eax
        mov eax, edi
        xor edx, edx
        div esi
        test edx, edx
        cmovne esi, edx
        test r14, r14
        jne ijg_jdmainct_LBB2_13
        lea eax, [rsi - 1]
        cdq
        idiv ecx
        inc eax
        mov dword[r9 + 100], eax
ijg_jdmainct_LBB2_13:
        movsxd rax, dword[r9 + 128]
        mov rax, qword[r9 + 8*rax + 112]
        mov rax, qword[rax + 8*r14]
        add ecx, ecx
        movsxd rdx, esi
        test ecx, ecx
        cmovle ecx, r15d
        lea rsi, [rax + 8*rdx]
        xor edi, edi
ijg_jdmainct_LBB2_14:
        cmp rcx, rdi
        je ijg_jdmainct_LBB2_16
        mov r13, qword[rax + 8*rdx - 8]
        mov qword[rsi + 8*rdi], r13
        inc rdi
        jmp ijg_jdmainct_LBB2_14
ijg_jdmainct_LBB2_16:
        inc r14
        add r10, 96
        jmp ijg_jdmainct_LBB2_10
ijg_jdmainct_LBB2_17:
        mov rdi, qword[rbp - 48]
        mov dword[rdi + 132], 1
        mov r14, qword[rbp - 64]
        mov r15, qword[rbp - 56]
ijg_jdmainct_LBB2_18:
        mov rax, qword[rbx + 600]
        movsxd rcx, dword[rdi + 128]
        mov rsi, qword[rdi + 8*rcx + 112]
        lea rdx, [rdi + 96]
        mov ecx, dword[rdi + 100]
        mov dword[rsp], r12d
        mov rdi, rbx
        mov r8, r15
        mov r9, r14
        call qword[rax + 8]
        mov rcx, qword[rbp - 48]
        mov eax, dword[rcx + 96]
        cmp eax, dword[rcx + 100]
        jb ijg_jdmainct_LBB2_22
        cmp dword[rcx + 136], 1
        jne ijg_jdmainct_LBB2_20
        mov rax, qword[rbx + 584]
        mov qword[rbp - 80], rax
        mov eax, dword[rbx + 428]
        mov r9, qword[rbx + 304]
        mov ecx, dword[rbx + 56]
        lea edi, [rax + 1]
        mov qword[rbp - 72], rax
        lea r10d, [rax + 2]
        xor r11d, r11d
        test ecx, ecx
        cmovle ecx, r11d
        mov qword[rbp - 64], rcx
        mov dword[rbp - 56], edi
ijg_jdmainct_LBB2_24:
        cmp r11, qword[rbp - 64]
        je ijg_jdmainct_LBB2_25
        mov eax, dword[r9 + 40]
        imul eax, dword[r9 + 12]
        cdq
        idiv dword[rbp - 72]
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rdx + 112]
        mov rdx, qword[rdx + 120]
        mov rsi, qword[rcx + 8*r11]
        mov rbx, qword[rdx + 8*r11]
        mov ecx, eax
        imul ecx, edi
        movsxd r8, eax
        mov rdi, r10
        imul eax, r10d
        movsxd rdx, eax
        test r8d, r8d
        mov eax, 0
        cmovg eax, r8d
        movsxd rcx, ecx
        lea r14, [rbx + 8*rdx]
        lea r15, [rsi + 8*rdx]
        shl r8, 3
        mov r12, rbx
        sub r12, r8
        mov rdx, rsi
        sub rdx, r8
        lea r13, [rbx + 8*rcx]
        lea r8, [rsi + 8*rcx]
        shl rax, 3
        xor ecx, ecx
ijg_jdmainct_LBB2_27:
        cmp rax, rcx
        je ijg_jdmainct_LBB2_29
        mov r10, qword[r8 + rcx]
        mov qword[rdx + rcx], r10
        mov r10, qword[r13 + rcx]
        mov qword[r12 + rcx], r10
        mov r10, qword[rsi + rcx]
        mov qword[r15 + rcx], r10
        mov r10, qword[rbx + rcx]
        mov qword[r14 + rcx], r10
        add rcx, 8
        jmp ijg_jdmainct_LBB2_27
ijg_jdmainct_LBB2_29:
        inc r11
        add r9, 96
        mov r10, rdi
        mov edi, dword[rbp - 56]
        jmp ijg_jdmainct_LBB2_24
ijg_jdmainct_LBB2_20:
        mov r10d, dword[rbx + 428]
        lea edi, [r10 + 1]
        add r10d, 2
        jmp ijg_jdmainct_LBB2_21
ijg_jdmainct_LBB2_25:
        mov rcx, qword[rbp - 48]
ijg_jdmainct_LBB2_21:
        xor byte[rcx + 128], 1
        and dword[rcx + 104], 0
        mov dword[rcx + 96], edi
        mov dword[rcx + 100], r10d
        mov dword[rcx + 132], 2
ijg_jdmainct_LBB2_22:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmainct_process_data_simple_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, ecx
        mov rbx, rdx
        mov r14, rsi
        mov r12, rdi
        mov r13, qword[rdi + 584]
        mov ecx, dword[r13 + 100]
        cmp dword[r13 + 96], ecx
        jb ijg_jdmainct_LBB3_3
        mov rax, qword[r12 + 592]
        lea rsi, [r13 + 16]
        mov rdi, r12
        call qword[rax + 24]
        test eax, eax
        je ijg_jdmainct_LBB3_4
        and dword[r13 + 96], 0
        mov ecx, dword[r13 + 100]
ijg_jdmainct_LBB3_3:
        lea rdx, [r13 + 96]
        mov rax, qword[r12 + 600]
        add r13, 16
        mov dword[rsp], r15d
        mov rdi, r12
        mov rsi, r13
        mov r8, r14
        mov r9, rbx
        call qword[rax + 8]
ijg_jdmainct_LBB3_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
jpeg_resync_to_restart:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, esi
        mov rbx, rdi
        mov r12d, dword[rdi + 572]
        mov rax, qword[rdi]
        mov dword[rax + 40], 124
        mov dword[rax + 44], r12d
        mov rax, qword[rdi]
        mov dword[rax + 48], esi
        mov rax, qword[rdi]
        push -1
        pop rsi
        call qword[rax + 8]
        lea ecx, [r14 + 1]
        and ecx, 7
        mov eax, 208
        or ecx, eax
        mov dword[rbp - 52], ecx
        lea ecx, [r14 + 2]
        and ecx, 7
        or ecx, eax
        mov dword[rbp - 48], ecx
        lea ecx, [r14 - 1]
        and ecx, 7
        or ecx, eax
        mov dword[rbp - 44], ecx
        add r14d, 6
        and r14d, 7
        or r14d, eax
        push 3
        pop r13
ijg_jdmarker_LBB0_1:
        push 2
        pop r15
        cmp r12d, 192
        jge ijg_jdmarker_LBB0_2
ijg_jdmarker_LBB0_7:
        mov rax, qword[rbx]
        mov dword[rax + 40], 99
        mov dword[rax + 44], r12d
        mov rax, qword[rbx]
        mov dword[rax + 48], r15d
        mov rax, qword[rbx]
        mov rdi, rbx
        push 4
        pop rsi
        call qword[rax + 8]
        cmp r15d, 2
        jne ijg_jdmarker_LBB0_8
        mov rdi, rbx
        call ijg_jdmarker_next_marker
        test eax, eax
        je ijg_jdmarker_LBB0_12
        mov r12d, dword[rbx + 572]
        jmp ijg_jdmarker_LBB0_1
ijg_jdmarker_LBB0_2:
        lea eax, [r12 - 216]
        mov r15d, r13d
        cmp eax, -8
        jb ijg_jdmarker_LBB0_7
        mov r15d, r13d
        cmp r12d, dword[rbp - 52]
        je ijg_jdmarker_LBB0_7
        mov r15d, r13d
        cmp r12d, dword[rbp - 48]
        je ijg_jdmarker_LBB0_7
        push 2
        pop r15
        cmp r12d, dword[rbp - 44]
        je ijg_jdmarker_LBB0_7
        xor r15d, r15d
        cmp r12d, r14d
        sete r15b
        inc r15d
        jmp ijg_jdmarker_LBB0_7
ijg_jdmarker_LBB0_8:
        cmp r15d, 3
        je ijg_jdmarker_LBB0_9
        and dword[rbx + 572], 0
ijg_jdmarker_LBB0_9:
        push 1
        pop rax
        jmp ijg_jdmarker_LBB0_13
ijg_jdmarker_LBB0_12:
        xor eax, eax
ijg_jdmarker_LBB0_13:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmarker_next_marker:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov r14, qword[rdi + 40]
        mov r15, qword[r14]
        mov r12, qword[r14 + 8]
ijg_jdmarker_LBB1_1:
        test r12, r12
        jne ijg_jdmarker_LBB1_5
ijg_jdmarker_LBB1_2:
        mov rdi, rbx
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB1_3
        mov r15, qword[r14]
        mov r12, qword[r14 + 8]
ijg_jdmarker_LBB1_5:
        inc r15
        dec r12
ijg_jdmarker_LBB1_6:
        cmp byte[r15 - 1], -1
        je ijg_jdmarker_LBB1_8
        mov rax, qword[rbx + 616]
        inc dword[rax + 36]
        mov qword[r14], r15
        mov qword[r14 + 8], r12
        inc r15
        add r12, -1
        jae ijg_jdmarker_LBB1_2
        jmp ijg_jdmarker_LBB1_6
ijg_jdmarker_LBB1_8:
        test r12, r12
        jne ijg_jdmarker_LBB1_11
        mov rdi, rbx
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB1_3
        mov r15, qword[r14]
        mov r12, qword[r14 + 8]
ijg_jdmarker_LBB1_11:
        dec r12
        movzx r13d, byte[r15]
        inc r15
        cmp r13d, 255
        je ijg_jdmarker_LBB1_8
        test r13d, r13d
        jne ijg_jdmarker_LBB1_14
        mov rax, qword[rbx + 616]
        add dword[rax + 36], 2
        mov qword[r14], r15
        mov qword[r14 + 8], r12
        jmp ijg_jdmarker_LBB1_1
ijg_jdmarker_LBB1_14:
        mov rax, qword[rbx + 616]
        mov eax, dword[rax + 36]
        test eax, eax
        je ijg_jdmarker_LBB1_16
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 119
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov dword[rax + 48], r13d
        mov rax, qword[rbx]
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
        mov rax, qword[rbx + 616]
        and dword[rax + 36], 0
ijg_jdmarker_LBB1_16:
        mov dword[rbx + 572], r13d
        mov qword[r14], r15
        mov qword[r14 + 8], r12
        push 1
        pop rax
        jmp ijg_jdmarker_LBB1_17
ijg_jdmarker_LBB1_3:
        xor eax, eax
ijg_jdmarker_LBB1_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
jinit_marker_reader:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        mov edx, 264
        xor esi, esi
        call qword[rax]
        mov qword[rbx + 616], rax
        lea rcx, [ijg_jdmarker_reset_marker_reader]
        mov qword[rax], rcx
        lea rcx, [ijg_jdmarker_read_markers]
        mov qword[rax + 8], rcx
        lea rcx, [ijg_jdmarker_read_restart_marker]
        mov qword[rax + 16], rcx
        lea rcx, [ijg_jdmarker_skip_variable]
        mov qword[rax + 40], rcx
        and dword[rax + 176], 0
        push -64
        pop rdx
ijg_jdmarker_LBB2_1:
        test rdx, rdx
        je ijg_jdmarker_LBB2_3
        mov qword[rax + 2*rdx + 176], rcx
        and dword[rax + rdx + 244], 0
        add rdx, 4
        jmp ijg_jdmarker_LBB2_1
ijg_jdmarker_LBB2_3:
        lea rcx, [ijg_jdmarker_get_interesting_appn]
        mov qword[rax + 48], rcx
        mov qword[rax + 160], rcx
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp ijg_jdmarker_reset_marker_reader
ijg_jdmarker_reset_marker_reader:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 616]
        and qword[rdi + 304], 0
        and dword[rdi + 172], 0
        and dword[rdi + 572], 0
        and qword[rax + 24], 0
        and dword[rax + 36], 0
        and qword[rax + 248], 0
        pop rbp
        ret
ijg_jdmarker_read_markers:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 360
        mov r14, rdi
        lea rax, [rdi + 264]
        mov qword[rbp - 144], rax
        lea rax, [rdi + 232]
        mov qword[rbp - 136], rax
        mov ebx, dword[rdi + 572]
        mov qword[rbp - 48], rdi
ijg_jdmarker_LBB4_1:
        test ebx, ebx
        jne ijg_jdmarker_LBB4_16
        mov rax, qword[r14 + 616]
        cmp dword[rax + 24], 0
        je ijg_jdmarker_LBB4_3
        mov rdi, r14
        call ijg_jdmarker_next_marker
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov ebx, dword[r14 + 572]
        jmp ijg_jdmarker_LBB4_16
ijg_jdmarker_LBB4_3:
        mov r14, qword[r14 + 40]
        mov r15, qword[r14 + 8]
        test r15, r15
        jne ijg_jdmarker_LBB4_7
        mov rdi, qword[rbp - 48]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[r14 + 8]
ijg_jdmarker_LBB4_7:
        mov r12, qword[r14]
        movzx r13d, byte[r12]
        dec r15
        je ijg_jdmarker_LBB4_9
        inc r12
        jmp ijg_jdmarker_LBB4_11
ijg_jdmarker_LBB4_9:
        mov rdi, qword[rbp - 48]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r12, qword[r14]
        mov r15, qword[r14 + 8]
ijg_jdmarker_LBB4_11:
        mov al, byte[r12]
        movzx ebx, al
        mov eax, r13d
        not al
        mov ecx, ebx
        xor cl, -40
        or cl, al
        je ijg_jdmarker_LBB4_13
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 55
        mov dword[rax + 44], r13d
        mov rax, qword[rdi]
        mov dword[rax + 48], ebx
        mov rax, qword[rdi]
        call qword[rax]
ijg_jdmarker_LBB4_13:
        dec r15
        inc r12
        mov rax, qword[rbp - 48]
        mov dword[rax + 572], ebx
        mov qword[r14], r12
        mov qword[r14 + 8], r15
        mov r14, rax
ijg_jdmarker_LBB4_16:
        lea eax, [rbx - 224]
        cmp eax, 16
        jb ijg_jdmarker_LBB4_357
        lea eax, [rbx - 208]
        cmp eax, 8
        jb ijg_jdmarker_LBB4_359
        lea eax, [rbx - 197]
        cmp eax, 4
        jb ijg_jdmarker_LBB4_59
        lea eax, [rbx - 205]
        cmp eax, 3
        jb ijg_jdmarker_LBB4_59
        cmp ebx, 1
        je ijg_jdmarker_LBB4_359
        cmp ebx, 192
        je ijg_jdmarker_LBB4_51
        cmp ebx, 193
        je ijg_jdmarker_LBB4_55
        cmp ebx, 194
        je ijg_jdmarker_LBB4_56
        cmp ebx, 195
        je ijg_jdmarker_LBB4_59
        cmp ebx, 196
        je ijg_jdmarker_LBB4_133
        cmp ebx, 201
        je ijg_jdmarker_LBB4_57
        cmp ebx, 202
        je ijg_jdmarker_LBB4_58
        cmp ebx, 203
        je ijg_jdmarker_LBB4_59
        cmp ebx, 204
        je ijg_jdmarker_LBB4_107
        cmp ebx, 216
        je ijg_jdmarker_LBB4_45
        cmp ebx, 219
        je ijg_jdmarker_LBB4_169
        cmp ebx, 220
        je ijg_jdmarker_LBB4_360
        cmp ebx, 221
        je ijg_jdmarker_LBB4_233
        cmp ebx, 248
        je ijg_jdmarker_LBB4_251
        cmp ebx, 254
        je ijg_jdmarker_LBB4_358
        cmp ebx, 217
        je ijg_jdmarker_LBB4_365
        cmp ebx, 218
        je ijg_jdmarker_LBB4_38
        mov rax, qword[r14]
        mov dword[rax + 40], 70
        jmp ijg_jdmarker_LBB4_363
ijg_jdmarker_LBB4_357:
        mov rcx, qword[r14 + 616]
        mov rdi, r14
        call qword[rcx + 8*rax + 48]
ijg_jdmarker_LBB4_361:
        test eax, eax
        je ijg_jdmarker_LBB4_5
        jmp ijg_jdmarker_LBB4_364
ijg_jdmarker_LBB4_59:
        mov rax, qword[r14]
        mov dword[rax + 40], 63
ijg_jdmarker_LBB4_363:
        mov dword[rax + 44], ebx
        mov rax, qword[r14]
        mov rdi, r14
        call qword[rax]
        jmp ijg_jdmarker_LBB4_364
ijg_jdmarker_LBB4_359:
        mov rax, qword[r14]
        mov dword[rax + 40], 94
        mov dword[rax + 44], ebx
        mov rax, qword[r14]
        mov rdi, r14
        push 1
        pop rsi
        call qword[rax + 8]
        jmp ijg_jdmarker_LBB4_364
ijg_jdmarker_LBB4_56:
        xor r12d, r12d
        mov rdi, r14
        xor esi, esi
        push 1
        pop rdx
        jmp ijg_jdmarker_LBB4_53
ijg_jdmarker_LBB4_57:
        xor r12d, r12d
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        push 1
        pop rcx
        jmp ijg_jdmarker_LBB4_54
ijg_jdmarker_LBB4_133:
        mov r12, qword[r14 + 40]
        mov r15, qword[r12 + 8]
        test r15, r15
        jne ijg_jdmarker_LBB4_136
        mov rdi, r14
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[r12 + 8]
        mov r14, qword[rbp - 48]
ijg_jdmarker_LBB4_136:
        mov r13, qword[r12]
        movzx ebx, byte[r13]
        dec r15
        mov qword[rbp - 72], r12
        je ijg_jdmarker_LBB4_138
        inc r13
        jmp ijg_jdmarker_LBB4_140
ijg_jdmarker_LBB4_55:
        xor r12d, r12d
        mov rdi, r14
        xor esi, esi
        jmp ijg_jdmarker_LBB4_52
ijg_jdmarker_LBB4_107:
        mov r12, qword[r14 + 40]
        mov r14, qword[r12 + 8]
        test r14, r14
        jne ijg_jdmarker_LBB4_110
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12 + 8]
ijg_jdmarker_LBB4_110:
        mov r15, qword[r12]
        movzx ebx, byte[r15]
        dec r14
        mov qword[rbp - 64], r12
        je ijg_jdmarker_LBB4_112
        inc r15
        jmp ijg_jdmarker_LBB4_114
ijg_jdmarker_LBB4_58:
        xor r12d, r12d
        mov rdi, r14
        xor esi, esi
        push 1
        pop rcx
        mov edx, ecx
        jmp ijg_jdmarker_LBB4_54
ijg_jdmarker_LBB4_51:
        xor r12d, r12d
        mov rdi, r14
        push 1
        pop rsi
ijg_jdmarker_LBB4_52:
        xor edx, edx
ijg_jdmarker_LBB4_53:
        xor ecx, ecx
ijg_jdmarker_LBB4_54:
        call ijg_jdmarker_get_sof
        test eax, eax
        je ijg_jdmarker_LBB4_366
ijg_jdmarker_LBB4_364:
        and dword[r14 + 572], 0
        xor ebx, ebx
        jmp ijg_jdmarker_LBB4_1
ijg_jdmarker_LBB4_233:
        mov rbx, qword[r14 + 40]
        mov r14, qword[rbx + 8]
        test r14, r14
        jne ijg_jdmarker_LBB4_236
        mov rdi, qword[rbp - 48]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_236:
        mov r15, qword[rbx]
        movzx r12d, byte[r15]
        dec r14
        je ijg_jdmarker_LBB4_238
        inc r15
        jmp ijg_jdmarker_LBB4_240
ijg_jdmarker_LBB4_169:
        mov r12, qword[r14 + 40]
        mov r13, qword[r12 + 8]
        test r13, r13
        jne ijg_jdmarker_LBB4_172
        mov rdi, r14
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_172:
        mov r15, qword[r12]
        movzx ebx, byte[r15]
        dec r13
        mov qword[rbp - 80], r12
        je ijg_jdmarker_LBB4_174
        inc r15
        jmp ijg_jdmarker_LBB4_176
ijg_jdmarker_LBB4_45:
        mov rax, qword[r14]
        mov dword[rax + 40], 104
        mov rdi, r14
        push 1
        pop rsi
        call qword[rax + 8]
        mov rax, qword[r14 + 616]
        cmp dword[rax + 24], 0
        je ijg_jdmarker_LBB4_47
        mov rax, qword[r14]
        mov dword[rax + 40], 64
        mov rdi, r14
        call qword[rax]
ijg_jdmarker_LBB4_47:
        push -16
        pop rax
ijg_jdmarker_LBB4_48:
        test rax, rax
        je ijg_jdmarker_LBB4_50
        mov byte[r14 + rax + 340], 0
        mov byte[r14 + rax + 356], 1
        mov byte[r14 + rax + 372], 5
        inc rax
        jmp ijg_jdmarker_LBB4_48
ijg_jdmarker_LBB4_50:
        and qword[r14 + 372], 0
        and dword[r14 + 60], 0
        and qword[r14 + 396], 0
        mov word[r14 + 380], 257
        xor eax, eax
        mov byte[r14 + 382], al
        mov qword[r14 + 384], 65537
        mov byte[r14 + 392], al
        mov rax, qword[r14 + 616]
        mov dword[rax + 24], 1
        jmp ijg_jdmarker_LBB4_364
ijg_jdmarker_LBB4_251:
        mov r12, qword[r14 + 40]
        mov rbx, r14
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
        mov rax, qword[rbx + 616]
        cmp dword[rax + 28], 0
        jne ijg_jdmarker_LBB4_253
        mov rdi, qword[rbx]
        mov dword[rdi + 40], 60
        add rdi, 44
        lea rsi, [ijg_jdmarker_L_str_1]
        push 80
        pop rdx
        call strncpy
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdmarker_LBB4_253:
        cmp dword[rbx + 56], 3
        jl ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_258
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_258:
        movzx ebx, byte[r14]
        dec r13
        je ijg_jdmarker_LBB4_260
        inc r14
        jmp ijg_jdmarker_LBB4_262
ijg_jdmarker_LBB4_358:
        mov rax, qword[r14 + 616]
        mov rdi, r14
        call qword[rax + 40]
        jmp ijg_jdmarker_LBB4_361
ijg_jdmarker_LBB4_360:
        mov rdi, r14
        call ijg_jdmarker_skip_variable
        jmp ijg_jdmarker_LBB4_361
ijg_jdmarker_LBB4_138:
        mov rdi, r14
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[r12]
        mov r15, qword[r12 + 8]
        mov r14, qword[rbp - 48]
ijg_jdmarker_LBB4_140:
        shl ebx, 8
        dec r15
        movzx eax, byte[r13]
        inc r13
        add rbx, rax
        add rbx, -2
ijg_jdmarker_LBB4_141:
        cmp rbx, 17
        jl ijg_jdmarker_LBB4_166
        mov qword[rbp - 56], rbx
        test r15, r15
        jne ijg_jdmarker_LBB4_145
        mov rdi, r14
        mov rbx, qword[rbp - 72]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[rbx]
        mov r15, qword[rbx + 8]
        mov r14, qword[rbp - 48]
ijg_jdmarker_LBB4_145:
        movzx ecx, byte[r13]
        mov rax, qword[r14]
        mov dword[rax + 40], 82
        mov qword[rbp - 64], rcx
        mov dword[rax + 44], ecx
        mov rax, qword[r14]
        mov rdi, r14
        push 1
        pop rsi
        call qword[rax + 8]
        mov byte[rbp - 112], 0
        xor ebx, ebx
        push 1
        pop r12
ijg_jdmarker_LBB4_146:
        inc r13
        dec r15
        cmp r12, 17
        je ijg_jdmarker_LBB4_151
        test r15, r15
        jne ijg_jdmarker_LBB4_150
        mov rdi, r14
        mov r14, qword[rbp - 72]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[r14]
        mov r15, qword[r14 + 8]
        mov r14, qword[rbp - 48]
ijg_jdmarker_LBB4_150:
        movzx eax, byte[r13]
        mov byte[rbp + r12 - 112], al
        add ebx, eax
        inc r12
        jmp ijg_jdmarker_LBB4_146
ijg_jdmarker_LBB4_151:
        add qword[rbp - 56], -17
        mov rax, qword[r14]
        movd xmm0, dword[rbp - 111]
        pxor xmm1, xmm1
        punpcklbw xmm0, xmm1
        punpcklwd xmm0, xmm1
        movdqu dqword[rax + 44], xmm0
        movd xmm0, dword[rbp - 107]
        punpcklbw xmm0, xmm1
        punpcklwd xmm0, xmm1
        movdqu dqword[rax + 60], xmm0
        push 88
        pop rcx
        mov dword[rax + 40], ecx
        mov rdi, r14
        push 2
        pop r12
        mov esi, r12d
        call qword[rax + 8]
        mov rax, qword[r14]
        movd xmm0, dword[rbp - 103]
        pxor xmm1, xmm1
        punpcklbw xmm0, xmm1
        punpcklwd xmm0, xmm1
        movdqu dqword[rax + 44], xmm0
        movd xmm0, dword[rbp - 99]
        punpcklbw xmm0, xmm1
        punpcklwd xmm0, xmm1
        movdqu dqword[rax + 60], xmm0
        push 88
        pop rcx
        mov dword[rax + 40], ecx
        mov rdi, r14
        mov esi, r12d
        call qword[rax + 8]
        mov r12d, ebx
        cmp ebx, 256
        ja ijg_jdmarker_LBB4_153
        cmp qword[rbp - 56], r12
        jge ijg_jdmarker_LBB4_154
ijg_jdmarker_LBB4_153:
        mov rax, qword[r14]
        mov dword[rax + 40], 9
        mov rdi, r14
        call qword[rax]
ijg_jdmarker_LBB4_154:
        xor r14d, r14d
ijg_jdmarker_LBB4_155:
        cmp r12, r14
        je ijg_jdmarker_LBB4_160
        test r15, r15
        jne ijg_jdmarker_LBB4_159
        mov rdi, qword[rbp - 48]
        mov r15, qword[rbp - 72]
        call qword[r15 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[r15]
        mov r15, qword[r15 + 8]
ijg_jdmarker_LBB4_159:
        dec r15
        mov al, byte[r13]
        inc r13
        mov byte[rbp + r14 - 400], al
        inc r14
        jmp ijg_jdmarker_LBB4_155
ijg_jdmarker_LBB4_160:
        mov rsi, qword[rbp - 64]
        lea eax, [rsi - 16]
        test sil, 16
        mov rcx, qword[rbp - 144]
        lea rcx, [rcx + 8*rax]
        mov edx, esi
        cmove eax, esi
        mov rsi, qword[rbp - 136]
        lea rdx, [rsi + 8*rdx]
        cmovne rdx, rcx
        mov qword[rbp - 64], rdx
        cmp eax, 4
        mov r14, qword[rbp - 48]
        jl ijg_jdmarker_LBB4_162
        mov rcx, qword[r14]
        mov dword[rcx + 40], 31
        mov dword[rcx + 44], eax
        mov rax, qword[r14]
        mov rdi, r14
        call qword[rax]
ijg_jdmarker_LBB4_162:
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax]
        test rdi, rdi
        jne ijg_jdmarker_LBB4_164
        mov rdi, r14
        call jpeg_alloc_huff_table
        mov rdi, rax
        mov rax, qword[rbp - 64]
        mov qword[rax], rdi
ijg_jdmarker_LBB4_164:
        sub qword[rbp - 56], r12
        lea rsi, [rbp - 112]
        push 17
        pop rdx
        call memcpy
        test ebx, ebx
        mov rbx, qword[rbp - 56]
        je ijg_jdmarker_LBB4_141
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax]
        add rdi, 17
        lea rsi, [rbp - 400]
        mov rdx, r12
        call memcpy
        jmp ijg_jdmarker_LBB4_141
ijg_jdmarker_LBB4_112:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[r12]
        mov r14, qword[r12 + 8]
ijg_jdmarker_LBB4_114:
        shl ebx, 8
        movzx r12d, byte[r15]
        or r12, rbx
ijg_jdmarker_LBB4_115:
        inc r15
        dec r14
        cmp r12, 3
        jb ijg_jdmarker_LBB4_130
        test r14, r14
        jne ijg_jdmarker_LBB4_119
        mov rdi, qword[rbp - 48]
        mov rbx, qword[rbp - 64]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[rbx]
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_119:
        movzx r13d, byte[r15]
        dec r14
        mov qword[rbp - 72], r12
        je ijg_jdmarker_LBB4_121
        inc r15
        jmp ijg_jdmarker_LBB4_123
ijg_jdmarker_LBB4_121:
        mov rdi, qword[rbp - 48]
        mov rbx, qword[rbp - 64]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[rbx]
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_123:
        mov bl, byte[r15]
        movzx ecx, bl
        mov r12, qword[rbp - 48]
        mov rax, qword[r12]
        mov dword[rax + 40], 81
        mov dword[rax + 44], r13d
        mov rax, qword[r12]
        mov dword[rbp - 56], ecx
        mov dword[rax + 48], ecx
        mov rax, qword[r12]
        mov rdi, r12
        push 1
        pop rsi
        call qword[rax + 8]
        cmp r13b, 32
        jb ijg_jdmarker_LBB4_125
        mov rax, qword[r12]
        mov dword[rax + 40], 29
        mov dword[rax + 44], r13d
        mov rax, qword[r12]
        mov rdi, r12
        call qword[rax]
        jmp ijg_jdmarker_LBB4_126
ijg_jdmarker_LBB4_125:
        cmp r13b, 16
        jb ijg_jdmarker_LBB4_127
ijg_jdmarker_LBB4_126:
        add r13d, -16
        mov byte[r12 + r13 + 356], bl
ijg_jdmarker_LBB4_129:
        mov r12, qword[rbp - 72]
        add r12, -2
        jmp ijg_jdmarker_LBB4_115
ijg_jdmarker_LBB4_127:
        mov eax, ebx
        and al, 15
        mov ecx, r13d
        mov byte[r12 + rcx + 324], al
        shr bl, 4
        mov byte[r12 + rcx + 340], bl
        cmp al, bl
        jbe ijg_jdmarker_LBB4_129
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 30
        mov ecx, dword[rbp - 56]
        mov dword[rax + 44], ecx
        mov rax, qword[rdi]
        call qword[rax]
        jmp ijg_jdmarker_LBB4_129
ijg_jdmarker_LBB4_130:
        cmp r12, 2
        je ijg_jdmarker_LBB4_132
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 12
        call qword[rax]
ijg_jdmarker_LBB4_132:
        mov rax, qword[rbp - 64]
        mov qword[rax], r15
        mov qword[rax + 8], r14
        mov r14, qword[rbp - 48]
        jmp ijg_jdmarker_LBB4_364
ijg_jdmarker_LBB4_238:
        mov rdi, qword[rbp - 48]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[rbx]
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_240:
        shl r12d, 8
        movzx eax, byte[r15]
        or r12d, eax
        cmp r12d, 4
        je ijg_jdmarker_LBB4_242
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 12
        call qword[rax]
ijg_jdmarker_LBB4_242:
        dec r14
        je ijg_jdmarker_LBB4_244
        inc r15
        jmp ijg_jdmarker_LBB4_246
ijg_jdmarker_LBB4_174:
        mov rdi, r14
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_176:
        shl ebx, 8
        dec r13
        movzx eax, byte[r15]
        inc r15
        add rbx, rax
        add rbx, -2
ijg_jdmarker_LBB4_177:
        test rbx, rbx
        jle ijg_jdmarker_LBB4_230
        test r13, r13
        jne ijg_jdmarker_LBB4_181
        mov r12, rbx
        mov rdi, r14
        mov rbx, qword[rbp - 80]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[rbx]
        mov r13, qword[rbx + 8]
        mov rbx, r12
ijg_jdmarker_LBB4_181:
        movzx ecx, byte[r15]
        mov eax, ecx
        shr eax, 4
        mov r12, r14
        mov qword[rbp - 72], rcx
        mov r14d, ecx
        and r14d, 15
        mov rcx, qword[r12]
        mov dword[rcx + 40], 83
        mov dword[rcx + 44], r14d
        mov rcx, qword[r12]
        mov dword[rcx + 48], eax
        mov rax, qword[r12]
        mov rdi, r12
        push 1
        pop rsi
        call qword[rax + 8]
        cmp r14d, 4
        jb ijg_jdmarker_LBB4_183
        mov rax, qword[r12]
        mov dword[rax + 40], 32
        mov dword[rax + 44], r14d
        mov rax, qword[r12]
        mov rdi, r12
        call qword[rax]
ijg_jdmarker_LBB4_183:
        mov r12, qword[r12 + 8*r14 + 200]
        test r12, r12
        jne ijg_jdmarker_LBB4_185
        mov qword[rbp - 56], rbx
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        call jpeg_alloc_quant_table
        mov r12, rax
        mov qword[rbx + 8*r14 + 200], rax
        mov rbx, qword[rbp - 56]
ijg_jdmarker_LBB4_185:
        lea rcx, [rbx - 1]
        cmp byte[rbp - 72], 16
        mov qword[rbp - 128], rcx
        push 64
        pop rdx
        jae ijg_jdmarker_LBB4_186
        cmp rbx, 64
        mov r14, qword[rbp - 48]
        ja ijg_jdmarker_LBB4_208
        xor eax, eax
ijg_jdmarker_LBB4_192:
        cmp rax, 64
        je ijg_jdmarker_LBB4_193
        mov word[r12 + 2*rax], 1
        inc rax
        jmp ijg_jdmarker_LBB4_192
ijg_jdmarker_LBB4_186:
        cmp rbx, 128
        mov r14, qword[rbp - 48]
        ja ijg_jdmarker_LBB4_208
        xor eax, eax
ijg_jdmarker_LBB4_188:
        cmp rax, 64
        je ijg_jdmarker_LBB4_195
        mov word[r12 + 2*rax], 1
        inc rax
        jmp ijg_jdmarker_LBB4_188
ijg_jdmarker_LBB4_193:
        mov rdx, rcx
        jmp ijg_jdmarker_LBB4_196
ijg_jdmarker_LBB4_195:
        mov rdx, rcx
        shr rdx, 1
ijg_jdmarker_LBB4_196:
        cmp edx, 4
        je ijg_jdmarker_LBB4_197
        cmp edx, 49
        je ijg_jdmarker_LBB4_207
        cmp edx, 16
        je ijg_jdmarker_LBB4_204
        cmp edx, 25
        je ijg_jdmarker_LBB4_205
        cmp edx, 36
        je ijg_jdmarker_LBB4_206
        cmp edx, 9
        jne ijg_jdmarker_LBB4_208
        lea rax, [jpeg_natural_order3]
        jmp ijg_jdmarker_LBB4_209
ijg_jdmarker_LBB4_208:
        lea rax, [jpeg_natural_order]
ijg_jdmarker_LBB4_209:
        mov qword[rbp - 64], rax
        test rdx, rdx
        mov eax, 0
        mov qword[rbp - 120], rdx
        cmovg rax, rdx
        mov qword[rbp - 56], rax
        xor ebx, ebx
ijg_jdmarker_LBB4_210:
        dec r13
        inc r15
        cmp qword[rbp - 56], rbx
        je ijg_jdmarker_LBB4_225
        cmp byte[rbp - 72], 16
        jae ijg_jdmarker_LBB4_212
        test r13, r13
        jne ijg_jdmarker_LBB4_223
        mov rdi, r14
        mov r13, qword[rbp - 80]
        call qword[r13 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[r13]
        mov r13, qword[r13 + 8]
ijg_jdmarker_LBB4_223:
        movzx eax, byte[r15]
        jmp ijg_jdmarker_LBB4_224
ijg_jdmarker_LBB4_212:
        test r13, r13
        jne ijg_jdmarker_LBB4_215
        mov rdi, r14
        mov r14, qword[rbp - 80]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[r14]
        mov r13, qword[r14 + 8]
ijg_jdmarker_LBB4_215:
        movzx r14d, byte[r15]
        dec r13
        je ijg_jdmarker_LBB4_217
        inc r15
        jmp ijg_jdmarker_LBB4_219
ijg_jdmarker_LBB4_217:
        mov rdi, qword[rbp - 48]
        mov r13, qword[rbp - 80]
        call qword[r13 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[r13]
        mov r13, qword[r13 + 8]
ijg_jdmarker_LBB4_219:
        shl r14d, 8
        movzx eax, byte[r15]
        or eax, r14d
        mov r14, qword[rbp - 48]
ijg_jdmarker_LBB4_224:
        mov rcx, qword[rbp - 64]
        movsxd rcx, dword[rcx + 4*rbx]
        mov word[r12 + 2*rcx], ax
        inc rbx
        jmp ijg_jdmarker_LBB4_210
ijg_jdmarker_LBB4_225:
        mov rax, qword[r14]
        cmp dword[rax + 124], 2
        jl ijg_jdmarker_LBB4_229
        xor ebx, ebx
ijg_jdmarker_LBB4_227:
        cmp rbx, 63
        ja ijg_jdmarker_LBB4_229
        mov rax, qword[r14]
        movq xmm0, qword[r12 + 2*rbx]
        pxor xmm1, xmm1
        punpcklwd xmm0, xmm1
        movdqu dqword[rax + 44], xmm0
        movq xmm0, qword[r12 + 2*rbx + 8]
        punpcklwd xmm0, xmm1
        movdqu dqword[rax + 60], xmm0
        mov dword[rax + 40], 95
        mov rdi, r14
        push 2
        pop rsi
        call qword[rax + 8]
        add rbx, 8
        jmp ijg_jdmarker_LBB4_227
ijg_jdmarker_LBB4_229:
        cmp byte[rbp - 72], 16
        mov rdx, qword[rbp - 120]
        mov rax, rdx
        mov ecx, 0
        cmovb rax, rcx
        add rax, rdx
        mov rcx, qword[rbp - 128]
        sub rcx, rax
        mov rbx, rcx
        jmp ijg_jdmarker_LBB4_177
ijg_jdmarker_LBB4_204:
        lea rax, [jpeg_natural_order4]
        jmp ijg_jdmarker_LBB4_209
ijg_jdmarker_LBB4_206:
        lea rax, [jpeg_natural_order6]
        jmp ijg_jdmarker_LBB4_209
ijg_jdmarker_LBB4_205:
        lea rax, [jpeg_natural_order5]
        jmp ijg_jdmarker_LBB4_209
ijg_jdmarker_LBB4_207:
        lea rax, [jpeg_natural_order7]
        jmp ijg_jdmarker_LBB4_209
ijg_jdmarker_LBB4_197:
        lea rax, [jpeg_natural_order2]
        jmp ijg_jdmarker_LBB4_209
ijg_jdmarker_LBB4_244:
        mov rdi, qword[rbp - 48]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[rbx]
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_246:
        movzx r12d, byte[r15]
        dec r14
        je ijg_jdmarker_LBB4_248
        inc r15
        jmp ijg_jdmarker_LBB4_250
ijg_jdmarker_LBB4_248:
        mov rdi, qword[rbp - 48]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r15, qword[rbx]
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_250:
        shl r12d, 8
        dec r14
        movzx r13d, byte[r15]
        inc r15
        or r13d, r12d
        mov r12, qword[rbp - 48]
        mov rax, qword[r12]
        mov dword[rax + 40], 84
        mov dword[rax + 44], r13d
        mov rax, qword[r12]
        mov rdi, r12
        push 1
        pop rsi
        call qword[rax + 8]
        mov dword[r12 + 372], r13d
        mov qword[rbx], r15
        mov qword[rbx + 8], r14
        mov r14, r12
        jmp ijg_jdmarker_LBB4_364
ijg_jdmarker_LBB4_260:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_262:
        shl ebx, 8
        movzx eax, byte[r14]
        or ebx, eax
        cmp ebx, 24
        je ijg_jdmarker_LBB4_264
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 12
        call qword[rax]
ijg_jdmarker_LBB4_264:
        dec r13
        je ijg_jdmarker_LBB4_266
        inc r14
        jmp ijg_jdmarker_LBB4_268
ijg_jdmarker_LBB4_266:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_268:
        cmp byte[r14], 13
        je ijg_jdmarker_LBB4_270
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 70
        mov ecx, dword[rdi + 572]
        mov dword[rax + 44], ecx
        mov rax, qword[rdi]
        call qword[rax]
ijg_jdmarker_LBB4_270:
        dec r13
        je ijg_jdmarker_LBB4_272
        inc r14
        jmp ijg_jdmarker_LBB4_274
ijg_jdmarker_LBB4_272:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_274:
        movzx ebx, byte[r14]
        dec r13
        je ijg_jdmarker_LBB4_276
        inc r14
        jmp ijg_jdmarker_LBB4_278
ijg_jdmarker_LBB4_276:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_278:
        shl ebx, 8
        dec r13
        movzx eax, byte[r14]
        inc r14
        or eax, ebx
        cmp eax, 255
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_282
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_282:
        dec r13
        cmp byte[r14], 3
        lea r14, [r14 + 1]
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_286
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_286:
        dec r13
        movzx ecx, byte[r14]
        inc r14
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 304]
        cmp dword[rax + 96], ecx
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_290
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
        mov rax, qword[rbx + 304]
ijg_jdmarker_LBB4_290:
        dec r13
        movzx ecx, byte[r14]
        inc r14
        cmp dword[rax], ecx
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_294
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
        mov rax, qword[rbx + 304]
ijg_jdmarker_LBB4_294:
        dec r13
        movzx ecx, byte[r14]
        inc r14
        cmp dword[rax + 192], ecx
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_298
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_298:
        dec r13
        xor eax, eax
        cmp al, byte[r14]
        lea r14, [r14 + 1]
        jno ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_302
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_302:
        mov bl, byte[r14]
        dec r13
        je ijg_jdmarker_LBB4_304
        inc r14
        mov rax, r14
        jmp ijg_jdmarker_LBB4_306
ijg_jdmarker_LBB4_230:
        je ijg_jdmarker_LBB4_232
        mov rax, qword[r14]
        mov dword[rax + 40], 12
        mov rdi, r14
        call qword[rax]
ijg_jdmarker_LBB4_232:
        mov rax, qword[rbp - 80]
        mov qword[rax], r15
        mov qword[rax + 8], r13
        jmp ijg_jdmarker_LBB4_364
ijg_jdmarker_LBB4_166:
        test rbx, rbx
        je ijg_jdmarker_LBB4_168
        mov rax, qword[r14]
        mov dword[rax + 40], 12
        mov rdi, r14
        call qword[rax]
ijg_jdmarker_LBB4_168:
        mov rax, qword[rbp - 72]
        mov qword[rax], r13
        mov qword[rax + 8], r15
        jmp ijg_jdmarker_LBB4_364
ijg_jdmarker_LBB4_304:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov rax, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_306:
        dec r13
        lea r14, [rax + 1]
        or bl, byte[rax]
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_310
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_310:
        mov bl, byte[r14]
        dec r13
        je ijg_jdmarker_LBB4_312
        inc r14
        mov rax, r14
        jmp ijg_jdmarker_LBB4_314
ijg_jdmarker_LBB4_312:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov rax, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_314:
        dec r13
        lea r14, [rax + 1]
        or bl, byte[rax]
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_318
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_318:
        dec r13
        cmp byte[r14], 0
        lea r14, [r14 + 1]
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_322
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_322:
        movzx ebx, byte[r14]
        dec r13
        je ijg_jdmarker_LBB4_324
        inc r14
        jmp ijg_jdmarker_LBB4_326
ijg_jdmarker_LBB4_324:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_326:
        shl ebx, 8
        dec r13
        movzx eax, byte[r14]
        inc r14
        or eax, ebx
        cmp eax, 1
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_330
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_330:
        mov bl, byte[r14]
        dec r13
        je ijg_jdmarker_LBB4_332
        inc r14
        mov rax, r14
        jmp ijg_jdmarker_LBB4_334
ijg_jdmarker_LBB4_332:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov rax, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_334:
        dec r13
        lea r14, [rax + 1]
        or bl, byte[rax]
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_338
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_338:
        dec r13
        cmp byte[r14], 0
        lea r14, [r14 + 1]
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_342
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_342:
        movzx ebx, byte[r14]
        dec r13
        je ijg_jdmarker_LBB4_344
        inc r14
        jmp ijg_jdmarker_LBB4_346
ijg_jdmarker_LBB4_344:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_346:
        shl ebx, 8
        dec r13
        movzx eax, byte[r14]
        inc r14
        or eax, ebx
        cmp eax, 1
        jne ijg_jdmarker_LBB4_254
        test r13, r13
        jne ijg_jdmarker_LBB4_350
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_350:
        mov bl, byte[r14]
        dec r13
        je ijg_jdmarker_LBB4_352
        inc r14
        mov rax, r14
        jmp ijg_jdmarker_LBB4_354
ijg_jdmarker_LBB4_254:
        mov rbx, qword[rbp - 48]
ijg_jdmarker_LBB4_355:
        mov rax, qword[rbx]
        mov dword[rax + 40], 28
        mov rdi, rbx
        call qword[rax]
ijg_jdmarker_LBB4_356:
        mov dword[rbx + 396], 1
        mov qword[r12], r14
        mov qword[r12 + 8], r13
        mov r14, rbx
        jmp ijg_jdmarker_LBB4_364
ijg_jdmarker_LBB4_352:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov rax, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB4_354:
        dec r13
        lea r14, [rax + 1]
        or bl, byte[rax]
        mov rbx, qword[rbp - 48]
        jne ijg_jdmarker_LBB4_355
        jmp ijg_jdmarker_LBB4_356
ijg_jdmarker_LBB4_365:
        mov rax, qword[r14]
        mov dword[rax + 40], 87
        push 1
        pop rsi
        mov rdi, r14
        call qword[rax + 8]
        and dword[r14 + 572], 0
        push 2
        pop r12
        jmp ijg_jdmarker_LBB4_366
ijg_jdmarker_LBB4_38:
        mov rcx, qword[r14 + 40]
        mov r13, qword[rcx]
        mov rax, r14
        mov qword[rbp - 56], rcx
        mov r14, qword[rcx + 8]
        mov rax, qword[rax + 616]
        cmp dword[rax + 28], 0
        jne ijg_jdmarker_LBB4_40
        mov rbx, qword[rbp - 48]
        mov rdi, qword[rbx]
        mov dword[rdi + 40], 60
        add rdi, 44
        lea rsi, [ijg_jdmarker_L_str]
        push 80
        pop rdx
        call strncpy
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdmarker_LBB4_40:
        test r14, r14
        jne ijg_jdmarker_LBB4_43
        mov rdi, qword[rbp - 48]
        mov rbx, qword[rbp - 56]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[rbx]
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_43:
        movzx ebx, byte[r13]
        dec r14
        je ijg_jdmarker_LBB4_60
        inc r13
        jmp ijg_jdmarker_LBB4_62
ijg_jdmarker_LBB4_60:
        mov rdi, qword[rbp - 48]
        mov r14, qword[rbp - 56]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[r14]
        mov r14, qword[r14 + 8]
ijg_jdmarker_LBB4_62:
        movzx r12d, byte[r13]
        dec r14
        je ijg_jdmarker_LBB4_64
        inc r13
        jmp ijg_jdmarker_LBB4_66
ijg_jdmarker_LBB4_64:
        mov rdi, qword[rbp - 48]
        mov r14, qword[rbp - 56]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[r14]
        mov r14, qword[r14 + 8]
ijg_jdmarker_LBB4_66:
        shl ebx, 8
        or r12, rbx
        mov bl, byte[r13]
        movzx r15d, bl
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 105
        mov dword[rax + 44], r15d
        mov rax, qword[rdi]
        push 1
        pop rsi
        call qword[rax + 8]
        mov qword[rbp - 72], r15
        lea eax, [2*r15 + 6]
        cmp r12d, eax
        jne ijg_jdmarker_LBB4_70
        cmp bl, 4
        ja ijg_jdmarker_LBB4_70
        cmp qword[rbp - 72], 0
        jne ijg_jdmarker_LBB4_71
        mov rax, qword[rbp - 48]
        cmp dword[rax + 316], 0
        jne ijg_jdmarker_LBB4_71
ijg_jdmarker_LBB4_70:
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi]
        mov dword[rax + 40], 12
        call qword[rax]
ijg_jdmarker_LBB4_71:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov dword[rax + 448], ecx
        xor ebx, ebx
ijg_jdmarker_LBB4_72:
        inc r13
        dec r14
        cmp rbx, qword[rbp - 72]
        je ijg_jdmarker_LBB4_93
        test r14, r14
        jne ijg_jdmarker_LBB4_76
        mov rdi, qword[rbp - 48]
        mov r14, qword[rbp - 56]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[r14]
        mov r14, qword[r14 + 8]
ijg_jdmarker_LBB4_76:
        dec r14
        movzx eax, byte[r13]
        inc r13
        xor ecx, ecx
ijg_jdmarker_LBB4_77:
        cmp rbx, rcx
        je ijg_jdmarker_LBB4_83
        mov rdx, qword[rbp - 48]
        mov rdx, qword[rdx + 8*rcx + 456]
        inc rcx
        cmp dword[rdx], eax
        jne ijg_jdmarker_LBB4_77
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 456]
        mov eax, dword[rax]
        push 58
        pop rcx
ijg_jdmarker_LBB4_80:
        lea rdx, [rcx - 57]
        cmp rdx, rbx
        jae ijg_jdmarker_LBB4_82
        mov rdx, qword[rbp - 48]
        mov rdx, qword[rdx + 8*rcx]
        mov edx, dword[rdx]
        cmp edx, eax
        cmovg eax, edx
        inc rcx
        jmp ijg_jdmarker_LBB4_80
ijg_jdmarker_LBB4_82:
        inc eax
ijg_jdmarker_LBB4_83:
        mov rdx, qword[rbp - 48]
        mov rcx, qword[rdx + 304]
        mov edx, dword[rdx + 56]
        test edx, edx
        mov esi, 0
        cmovle edx, esi
        imul r12, rdx, 96
        add r12, rcx
ijg_jdmarker_LBB4_84:
        sub edx, 1
        jb ijg_jdmarker_LBB4_88
        cmp eax, dword[rcx]
        je ijg_jdmarker_LBB4_86
        add rcx, 96
        jmp ijg_jdmarker_LBB4_84
ijg_jdmarker_LBB4_88:
        mov r15, qword[rbp - 48]
        mov rcx, qword[r15]
        mov dword[rcx + 40], 4
        mov dword[rcx + 44], eax
        mov rax, qword[r15]
        mov rdi, r15
        call qword[rax]
        jmp ijg_jdmarker_LBB4_89
ijg_jdmarker_LBB4_86:
        mov r12, rcx
        mov r15, qword[rbp - 48]
ijg_jdmarker_LBB4_89:
        mov qword[r15 + 8*rbx + 456], r12
        test r14, r14
        jne ijg_jdmarker_LBB4_92
        mov rdi, r15
        mov r14, qword[rbp - 56]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[r14]
        mov r14, qword[r14 + 8]
ijg_jdmarker_LBB4_92:
        movzx eax, byte[r13]
        mov ecx, eax
        shr ecx, 4
        mov dword[r12 + 20], ecx
        and eax, 15
        mov dword[r12 + 24], eax
        mov rax, qword[r15]
        mov ecx, dword[r12]
        mov dword[rax + 44], ecx
        mov ecx, dword[r12 + 20]
        mov dword[rax + 48], ecx
        mov ecx, dword[r12 + 24]
        mov dword[rax + 52], ecx
        mov dword[rax + 40], 106
        mov rdi, r15
        push 1
        pop rsi
        call qword[rax + 8]
        inc rbx
        jmp ijg_jdmarker_LBB4_72
ijg_jdmarker_LBB4_93:
        test r14, r14
        jne ijg_jdmarker_LBB4_96
        mov rdi, qword[rbp - 48]
        mov rbx, qword[rbp - 56]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[rbx]
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_96:
        movzx eax, byte[r13]
        mov rdi, qword[rbp - 48]
        mov dword[rdi + 540], eax
        dec r14
        je ijg_jdmarker_LBB4_98
        inc r13
        jmp ijg_jdmarker_LBB4_100
ijg_jdmarker_LBB4_98:
        mov rbx, qword[rbp - 56]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[rbx]
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_100:
        movzx eax, byte[r13]
        mov rdi, qword[rbp - 48]
        mov dword[rdi + 544], eax
        dec r14
        je ijg_jdmarker_LBB4_102
        inc r13
        jmp ijg_jdmarker_LBB4_104
ijg_jdmarker_LBB4_102:
        mov rbx, qword[rbp - 56]
        call qword[rbx + 24]
        test eax, eax
        je ijg_jdmarker_LBB4_5
        mov r13, qword[rbx]
        mov r14, qword[rbx + 8]
ijg_jdmarker_LBB4_104:
        dec r14
        movzx eax, byte[r13]
        inc r13
        mov ecx, eax
        shr ecx, 4
        mov rbx, qword[rbp - 48]
        mov dword[rbx + 548], ecx
        and eax, 15
        mov dword[rbx + 552], eax
        mov rax, qword[rbx]
        mov ecx, dword[rbx + 540]
        mov dword[rax + 44], ecx
        mov ecx, dword[rbx + 544]
        mov dword[rax + 48], ecx
        mov ecx, dword[rbx + 548]
        mov dword[rax + 52], ecx
        mov ecx, dword[rbx + 552]
        mov dword[rax + 56], ecx
        mov dword[rax + 40], 107
        push 1
        pop r12
        mov rdi, rbx
        mov esi, r12d
        call qword[rax + 8]
        mov rax, qword[rbx + 616]
        and dword[rax + 32], 0
        cmp dword[rbp - 72], 0
        je ijg_jdmarker_LBB4_106
        inc dword[rbx + 172]
ijg_jdmarker_LBB4_106:
        mov rax, qword[rbp - 56]
        mov qword[rax], r13
        mov qword[rax + 8], r14
        and dword[rbx + 572], 0
        jmp ijg_jdmarker_LBB4_366
ijg_jdmarker_LBB4_5:
        xor r12d, r12d
ijg_jdmarker_LBB4_366:
        mov eax, r12d
        add rsp, 360
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmarker_read_restart_marker:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 572]
        test eax, eax
        jne ijg_jdmarker_LBB5_4
        mov rdi, rbx
        call ijg_jdmarker_next_marker
        test eax, eax
        je ijg_jdmarker_LBB5_2
        mov eax, dword[rbx + 572]
ijg_jdmarker_LBB5_4:
        mov rcx, qword[rbx + 616]
        mov esi, dword[rcx + 32]
        lea ecx, [rsi + 208]
        cmp eax, ecx
        jne ijg_jdmarker_LBB5_6
        mov rax, qword[rbx]
        mov dword[rax + 40], 100
        mov dword[rax + 44], esi
        mov rax, qword[rbx]
        push 3
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
        and dword[rbx + 572], 0
        jmp ijg_jdmarker_LBB5_7
ijg_jdmarker_LBB5_6:
        mov rax, qword[rbx + 40]
        mov rdi, rbx
        call qword[rax + 40]
        test eax, eax
        je ijg_jdmarker_LBB5_2
ijg_jdmarker_LBB5_7:
        mov rax, qword[rbx + 616]
        mov ecx, dword[rax + 32]
        inc ecx
        and ecx, 7
        mov dword[rax + 32], ecx
        push 1
        pop rax
        jmp ijg_jdmarker_LBB5_8
ijg_jdmarker_LBB5_2:
        xor eax, eax
ijg_jdmarker_LBB5_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
ijg_jdmarker_skip_variable:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov r14, qword[rdi + 40]
        mov r13, qword[r14 + 8]
        test r13, r13
        jne ijg_jdmarker_LBB6_4
        mov rdi, rbx
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB6_2
        mov r13, qword[r14 + 8]
ijg_jdmarker_LBB6_4:
        mov r15, qword[r14]
        movzx r12d, byte[r15]
        dec r13
        je ijg_jdmarker_LBB6_6
        mov qword[rbp - 48], r14
        inc r15
        jmp ijg_jdmarker_LBB6_8
ijg_jdmarker_LBB6_6:
        mov rdi, rbx
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB6_2
        mov r15, qword[r14]
        mov qword[rbp - 48], r14
        mov r13, qword[r14 + 8]
ijg_jdmarker_LBB6_8:
        shl r12d, 8
        dec r13
        movzx eax, byte[r15]
        inc r15
        mov r14, r12
        or r14, rax
        lea rdx, [r12 + rax]
        add rdx, -2
        mov rax, qword[rbx]
        mov dword[rax + 40], 93
        mov ecx, dword[rbx + 572]
        mov dword[rax + 44], ecx
        mov rax, qword[rbx]
        mov qword[rbp - 56], rdx
        mov dword[rax + 48], edx
        mov rax, qword[rbx]
        push 1
        pop r12
        mov rdi, rbx
        mov esi, r12d
        call qword[rax + 8]
        mov rax, qword[rbp - 48]
        mov qword[rax], r15
        mov qword[rax + 8], r13
        cmp r14, 3
        jb ijg_jdmarker_LBB6_10
        mov rax, qword[rbx + 40]
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        call qword[rax + 32]
        jmp ijg_jdmarker_LBB6_10
ijg_jdmarker_LBB6_2:
        xor r12d, r12d
ijg_jdmarker_LBB6_10:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmarker_get_interesting_appn:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 48], rdi
        mov r12, qword[rdi + 40]
        mov r13, qword[r12 + 8]
        test r13, r13
        jne ijg_jdmarker_LBB7_4
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB7_2
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB7_4:
        mov r14, qword[r12]
        movzx ebx, byte[r14]
        dec r13
        je ijg_jdmarker_LBB7_6
        inc r14
        jmp ijg_jdmarker_LBB7_8
ijg_jdmarker_LBB7_6:
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB7_2
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB7_8:
        shl ebx, 8
        movzx eax, byte[r14]
        mov rcx, rbx
        or rcx, rax
        add rax, rbx
        add rax, -2
        xor ebx, ebx
        cmp rcx, 3
        mov qword[rbp - 56], rax
        cmovb eax, ebx
        cmp rcx, 16
        push 14
        pop r15
        cmovb r15d, eax
ijg_jdmarker_LBB7_9:
        inc r14
        dec r13
        cmp r15, rbx
        je ijg_jdmarker_LBB7_14
        test r13, r13
        jne ijg_jdmarker_LBB7_13
        mov rdi, qword[rbp - 48]
        call qword[r12 + 24]
        test eax, eax
        je ijg_jdmarker_LBB7_2
        mov r14, qword[r12]
        mov r13, qword[r12 + 8]
ijg_jdmarker_LBB7_13:
        mov al, byte[r14]
        mov byte[rbp + rbx - 70], al
        inc rbx
        jmp ijg_jdmarker_LBB7_9
ijg_jdmarker_LBB7_14:
        mov rbx, qword[rbp - 56]
        sub rbx, r15
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 572]
        cmp eax, 238
        je ijg_jdmarker_LBB7_17
        cmp eax, 224
        jne ijg_jdmarker_LBB7_18
        lea rsi, [rbp - 70]
        mov rdi, qword[rbp - 48]
        mov edx, r15d
        mov rcx, rbx
        call ijg_jdmarker_examine_app0
        jmp ijg_jdmarker_LBB7_19
ijg_jdmarker_LBB7_2:
        xor r15d, r15d
        jmp ijg_jdmarker_LBB7_21
ijg_jdmarker_LBB7_17:
        lea rsi, [rbp - 70]
        mov rdi, qword[rbp - 48]
        mov edx, r15d
        mov rcx, rbx
        call ijg_jdmarker_examine_app14
        jmp ijg_jdmarker_LBB7_19
ijg_jdmarker_LBB7_18:
        mov rdi, qword[rbp - 48]
        mov rcx, qword[rdi]
        mov dword[rcx + 40], 70
        mov dword[rcx + 44], eax
        mov rax, qword[rdi]
        call qword[rax]
ijg_jdmarker_LBB7_19:
        mov qword[r12], r14
        mov qword[r12 + 8], r13
        push 1
        pop r15
        test rbx, rbx
        jle ijg_jdmarker_LBB7_21
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi + 40]
        mov rsi, rbx
        call qword[rax + 32]
ijg_jdmarker_LBB7_21:
        mov eax, r15d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
jpeg_save_markers:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 616]
        mov rcx, qword[rdi + 8]
        mov r8, qword[rcx + 96]
        add r8, -32
        mov ecx, edx
        cmp r8, rcx
        cmovge r8, rcx
        test r8d, r8d
        je ijg_jdmarker_LBB8_5
        cmp esi, 224
        jne ijg_jdmarker_LBB8_4
        cmp r8d, 14
        jae ijg_jdmarker_LBB8_4
        lea rdx, [ijg_jdmarker_save_marker]
        push 14
        pop rcx
        jmp ijg_jdmarker_LBB8_9
ijg_jdmarker_LBB8_5:
        cmp esi, 238
        lea rcx, [ijg_jdmarker_get_interesting_appn]
        lea rdx, [ijg_jdmarker_skip_variable]
        cmove rdx, rcx
        cmp esi, 224
        cmove rdx, rcx
        xor ecx, ecx
        jmp ijg_jdmarker_LBB8_6
ijg_jdmarker_LBB8_4:
        cmp r8d, 13
        push 12
        pop rcx
        cmovae ecx, r8d
        cmp esi, 238
        cmovne ecx, r8d
        lea rdx, [ijg_jdmarker_save_marker]
ijg_jdmarker_LBB8_6:
        cmp esi, 254
        jne ijg_jdmarker_LBB8_8
        mov qword[rax + 40], rdx
        mov dword[rax + 176], ecx
        jmp ijg_jdmarker_LBB8_10
ijg_jdmarker_LBB8_8:
        mov r8d, esi
        and r8d, -16
        cmp r8d, 224
        jne ijg_jdmarker_LBB8_11
ijg_jdmarker_LBB8_9:
        add esi, -224
        mov qword[rax + 8*rsi + 48], rdx
        mov dword[rax + 4*rsi + 180], ecx
ijg_jdmarker_LBB8_10:
        pop rbp
        ret
ijg_jdmarker_LBB8_11:
        mov rax, qword[rdi]
        mov dword[rax + 40], 70
        mov dword[rax + 44], esi
        mov rax, qword[rdi]
        pop rbp
        jmp qword[rax]
ijg_jdmarker_save_marker:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rsi, qword[rdi + 616]
        mov rax, qword[rsi + 248]
        mov rdx, qword[rdi + 40]
        mov r12, qword[rdx]
        mov rbx, qword[rdx + 8]
        test rax, rax
        mov qword[rbp - 48], rdi
        mov qword[rbp - 64], rsi
        je ijg_jdmarker_LBB9_1
        mov r14d, dword[rsi + 256]
        mov r15d, dword[rax + 16]
        mov r13, r14
        mov qword[rbp - 72], rax
        add r13, qword[rax + 24]
        mov qword[rbp - 56], 0
ijg_jdmarker_LBB9_13:
        cmp r14d, r15d
        jae ijg_jdmarker_LBB9_21
        mov qword[rdx], r12
        mov qword[rdx + 8], rbx
        mov dword[rsi + 256], r14d
        test rbx, rbx
        jne ijg_jdmarker_LBB9_17
        mov rbx, rdx
        call qword[rdx + 24]
        test eax, eax
        je ijg_jdmarker_LBB9_3
        mov r12, qword[rbx]
        mov rdx, rbx
        mov rbx, qword[rbx + 8]
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 64]
ijg_jdmarker_LBB9_17:
        mov rax, rbx
ijg_jdmarker_LBB9_18:
        add rax, -1
        setb cl
        cmp r14d, r15d
        jae ijg_jdmarker_LBB9_13
        test cl, cl
        je ijg_jdmarker_LBB9_13
        mov cl, byte[r12]
        inc r12
        mov byte[r13], cl
        inc r13
        inc r14d
        mov rbx, rax
        jmp ijg_jdmarker_LBB9_18
ijg_jdmarker_LBB9_21:
        mov r8, qword[rbp - 72]
        test r8, r8
        je ijg_jdmarker_LBB9_27
        mov rax, qword[rdi + 408]
        test rax, rax
        je ijg_jdmarker_LBB9_23
ijg_jdmarker_LBB9_24:
        mov rcx, rax
        mov rax, qword[rax]
        test rax, rax
        jne ijg_jdmarker_LBB9_24
        mov qword[rcx], r8
        jmp ijg_jdmarker_LBB9_26
ijg_jdmarker_LBB9_1:
        test rbx, rbx
        jne ijg_jdmarker_LBB9_5
        mov r14, rdx
        call qword[rdx + 24]
        test eax, eax
        je ijg_jdmarker_LBB9_3
        mov r12, qword[r14]
        mov rbx, qword[r14 + 8]
        mov rdi, qword[rbp - 48]
        mov rdx, r14
        mov rsi, qword[rbp - 64]
ijg_jdmarker_LBB9_5:
        movzx r14d, byte[r12]
        dec rbx
        je ijg_jdmarker_LBB9_7
        inc r12
        jmp ijg_jdmarker_LBB9_9
ijg_jdmarker_LBB9_23:
        mov qword[rdi + 408], r8
ijg_jdmarker_LBB9_26:
        mov r13, qword[r8 + 24]
        mov eax, dword[r8 + 12]
        sub eax, r15d
        mov qword[rbp - 56], rax
ijg_jdmarker_LBB9_27:
        and qword[rsi + 248], 0
        mov eax, dword[rdi + 572]
        mov r14, rdx
        cmp eax, 238
        je ijg_jdmarker_LBB9_30
        cmp eax, 224
        jne ijg_jdmarker_LBB9_31
        mov rsi, r13
        mov edx, r15d
        mov r13, qword[rbp - 56]
        mov rcx, r13
        call ijg_jdmarker_examine_app0
        jmp ijg_jdmarker_LBB9_32
ijg_jdmarker_LBB9_30:
        mov rsi, r13
        mov edx, r15d
        mov r13, qword[rbp - 56]
        mov rcx, r13
        call ijg_jdmarker_examine_app14
        jmp ijg_jdmarker_LBB9_32
ijg_jdmarker_LBB9_31:
        mov rcx, qword[rdi]
        mov dword[rcx + 40], 93
        mov dword[rcx + 44], eax
        mov r13, qword[rbp - 56]
        add r15d, r13d
        mov rax, qword[rdi]
        mov dword[rax + 48], r15d
        mov rax, qword[rdi]
        push 1
        pop rsi
        call qword[rax + 8]
ijg_jdmarker_LBB9_32:
        push 1
        pop r15
        mov qword[r14], r12
        mov qword[r14 + 8], rbx
        test r13, r13
        jle ijg_jdmarker_LBB9_34
        mov rdi, qword[rbp - 48]
        mov rax, qword[rdi + 40]
        mov rsi, r13
        call qword[rax + 32]
        jmp ijg_jdmarker_LBB9_34
ijg_jdmarker_LBB9_7:
        mov r15, rdx
        call qword[rdx + 24]
        test eax, eax
        je ijg_jdmarker_LBB9_3
        mov r12, qword[r15]
        mov rbx, qword[r15 + 8]
        mov rdi, qword[rbp - 48]
        mov rdx, r15
        mov rsi, qword[rbp - 64]
ijg_jdmarker_LBB9_9:
        shl r14d, 8
        dec rbx
        movzx eax, byte[r12]
        inc r12
        mov rcx, r14
        or rcx, rax
        lea r13, [r14 + rax]
        add r13, -2
        xor r14d, r14d
        cmp rcx, 2
        mov qword[rbp - 56], r13
        jb ijg_jdmarker_LBB9_10
        movsxd rax, dword[rdi + 572]
        lea rcx, [rsi + 176]
        cmp rax, 254
        lea rax, [rsi + 4*rax - 716]
        cmove rax, rcx
        mov r15d, dword[rax]
        cmp r15d, r13d
        cmovae r15d, r13d
        mov rax, qword[rdi + 8]
        mov qword[rbp - 80], rdx
        lea rdx, [r15 + 32]
        push 1
        pop rsi
        mov rdi, qword[rbp - 48]
        call qword[rax + 8]
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 80]
        mov rdi, qword[rbp - 48]
        and qword[rax], 0
        mov cl, byte[rdi + 572]
        mov byte[rax + 8], cl
        mov dword[rax + 12], r13d
        mov dword[rax + 16], r15d
        lea r13, [rax + 32]
        mov qword[rax + 24], r13
        mov qword[rbp - 72], rax
        mov qword[rsi + 248], rax
        and dword[rsi + 256], 0
        jmp ijg_jdmarker_LBB9_13
ijg_jdmarker_LBB9_3:
        xor r15d, r15d
ijg_jdmarker_LBB9_34:
        mov eax, r15d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmarker_LBB9_10:
        mov qword[rbp - 72], 0
        xor r15d, r15d
        xor r13d, r13d
        jmp ijg_jdmarker_LBB9_13
jpeg_set_marker_processor:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 616]
        cmp esi, 254
        jne ijg_jdmarker_LBB10_2
        mov qword[rax + 40], rdx
        jmp ijg_jdmarker_LBB10_4
ijg_jdmarker_LBB10_2:
        mov ecx, esi
        and ecx, -16
        cmp ecx, 224
        jne ijg_jdmarker_LBB10_5
        add esi, -224
        mov qword[rax + 8*rsi + 48], rdx
ijg_jdmarker_LBB10_4:
        pop rbp
        ret
ijg_jdmarker_LBB10_5:
        mov rax, qword[rdi]
        mov dword[rax + 40], 70
        mov dword[rax + 44], esi
        mov rax, qword[rdi]
        pop rbp
        jmp qword[rax]
ijg_jdmarker_get_sof:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov rax, qword[rdi + 40]
        mov r12, qword[rax]
        mov qword[rbp - 48], rax
        mov r13, qword[rax + 8]
        mov dword[rdi + 312], esi
        mov dword[rdi + 316], edx
        mov dword[rdi + 320], ecx
        test r13, r13
        jne ijg_jdmarker_LBB11_4
        mov rdi, rbx
        mov r14, qword[rbp - 48]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r14]
        mov r13, qword[r14 + 8]
ijg_jdmarker_LBB11_4:
        movzx r14d, byte[r12]
        dec r13
        je ijg_jdmarker_LBB11_6
        inc r12
        jmp ijg_jdmarker_LBB11_8
ijg_jdmarker_LBB11_6:
        mov rdi, rbx
        mov r15, qword[rbp - 48]
        call qword[r15 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r15]
        mov r13, qword[r15 + 8]
ijg_jdmarker_LBB11_8:
        movzx eax, byte[r12]
        mov qword[rbp - 56], rax
        dec r13
        je ijg_jdmarker_LBB11_10
        inc r12
        jmp ijg_jdmarker_LBB11_12
ijg_jdmarker_LBB11_10:
        mov rdi, rbx
        mov r15, qword[rbp - 48]
        call qword[r15 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r15]
        mov r13, qword[r15 + 8]
ijg_jdmarker_LBB11_12:
        movzx eax, byte[r12]
        mov dword[rbx + 296], eax
        dec r13
        je ijg_jdmarker_LBB11_14
        inc r12
        jmp ijg_jdmarker_LBB11_16
ijg_jdmarker_LBB11_14:
        mov rdi, rbx
        mov r15, qword[rbp - 48]
        call qword[r15 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r15]
        mov r13, qword[r15 + 8]
ijg_jdmarker_LBB11_16:
        movzx eax, byte[r12]
        shl eax, 8
        mov dword[rbx + 52], eax
        dec r13
        je ijg_jdmarker_LBB11_18
        inc r12
        jmp ijg_jdmarker_LBB11_20
ijg_jdmarker_LBB11_18:
        mov rdi, rbx
        mov r15, qword[rbp - 48]
        call qword[r15 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r15]
        mov r13, qword[r15 + 8]
        mov eax, dword[rbx + 52]
ijg_jdmarker_LBB11_20:
        movzx ecx, byte[r12]
        add ecx, eax
        mov dword[rbx + 52], ecx
        dec r13
        je ijg_jdmarker_LBB11_22
        inc r12
        jmp ijg_jdmarker_LBB11_24
ijg_jdmarker_LBB11_22:
        mov rdi, rbx
        mov r15, qword[rbp - 48]
        call qword[r15 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r15]
        mov r13, qword[r15 + 8]
ijg_jdmarker_LBB11_24:
        movzx eax, byte[r12]
        shl eax, 8
        mov dword[rbx + 48], eax
        dec r13
        je ijg_jdmarker_LBB11_26
        inc r12
        jmp ijg_jdmarker_LBB11_28
ijg_jdmarker_LBB11_26:
        mov rdi, rbx
        mov r15, qword[rbp - 48]
        call qword[r15 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r15]
        mov r13, qword[r15 + 8]
        mov eax, dword[rbx + 48]
ijg_jdmarker_LBB11_28:
        movzx ecx, byte[r12]
        add ecx, eax
        mov dword[rbx + 48], ecx
        dec r13
        je ijg_jdmarker_LBB11_30
        inc r12
        jmp ijg_jdmarker_LBB11_32
ijg_jdmarker_LBB11_30:
        mov rdi, rbx
        mov r15, qword[rbp - 48]
        call qword[r15 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r15]
        mov r13, qword[r15 + 8]
ijg_jdmarker_LBB11_32:
        shl r14d, 8
        mov rax, qword[rbp - 56]
        or rax, r14
        mov r14, rax
        movzx eax, byte[r12]
        mov dword[rbx + 56], eax
        mov rax, qword[rbx]
        mov ecx, dword[rbx + 572]
        mov dword[rax + 44], ecx
        mov ecx, dword[rbx + 48]
        mov dword[rax + 48], ecx
        mov ecx, dword[rbx + 52]
        mov dword[rax + 52], ecx
        mov ecx, dword[rbx + 56]
        mov dword[rax + 56], ecx
        mov dword[rax + 40], 102
        push 1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
        mov rax, qword[rbx + 616]
        cmp dword[rax + 28], 0
        je ijg_jdmarker_LBB11_34
        mov rax, qword[rbx]
        mov dword[rax + 40], 61
        mov rdi, rbx
        call qword[rax]
ijg_jdmarker_LBB11_34:
        add r14, -8
        cmp dword[rbx + 52], 0
        je ijg_jdmarker_LBB11_37
        cmp dword[rbx + 48], 0
        je ijg_jdmarker_LBB11_37
        mov eax, dword[rbx + 56]
        test eax, eax
        jg ijg_jdmarker_LBB11_38
ijg_jdmarker_LBB11_37:
        mov rax, qword[rbx]
        mov dword[rax + 40], 33
        mov rdi, rbx
        call qword[rax]
        mov eax, dword[rbx + 56]
ijg_jdmarker_LBB11_38:
        lea eax, [rax + 2*rax]
        cdqe
        cmp r14, rax
        je ijg_jdmarker_LBB11_40
        mov rax, qword[rbx]
        mov dword[rax + 40], 12
        mov rdi, rbx
        call qword[rax]
ijg_jdmarker_LBB11_40:
        cmp qword[rbx + 304], 0
        jne ijg_jdmarker_LBB11_42
        mov rax, qword[rbx + 8]
        movsxd rcx, dword[rbx + 56]
        imul rdx, rcx, 96
        push 1
        pop rsi
        mov rdi, rbx
        call qword[rax]
        mov qword[rbx + 304], rax
ijg_jdmarker_LBB11_42:
        xor edx, edx
        xor r15d, r15d
ijg_jdmarker_LBB11_43:
        inc r12
        dec r13
        cmp r15d, dword[rbx + 56]
        jge ijg_jdmarker_LBB11_63
        test r13, r13
        jne ijg_jdmarker_LBB11_47
        mov rdi, rbx
        mov r12, rdx
        mov r14, qword[rbp - 48]
        call qword[r14 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov rax, qword[r14]
        mov r13, qword[r14 + 8]
        mov rdx, r12
        mov r12, rax
ijg_jdmarker_LBB11_47:
        dec r13
        movzx eax, byte[r12]
        inc r12
        mov rcx, qword[rbx + 304]
        mov qword[rbp - 56], rdx
        lea r14, [rcx + rdx]
        mov edx, r15d
        mov rsi, rcx
ijg_jdmarker_LBB11_48:
        sub edx, 1
        jb ijg_jdmarker_LBB11_55
        cmp dword[rsi], eax
        je ijg_jdmarker_LBB11_50
        add rsi, 96
        jmp ijg_jdmarker_LBB11_48
ijg_jdmarker_LBB11_50:
        mov eax, dword[rcx]
        add rcx, 96
        mov r14, rcx
        push 1
        pop rcx
ijg_jdmarker_LBB11_51:
        cmp ecx, r15d
        jae ijg_jdmarker_LBB11_54
        mov edx, dword[r14]
        cmp edx, eax
        cmovg eax, edx
        inc ecx
        add r14, 96
        jmp ijg_jdmarker_LBB11_51
ijg_jdmarker_LBB11_54:
        inc eax
ijg_jdmarker_LBB11_55:
        mov dword[r14], eax
        mov dword[r14 + 4], r15d
        test r13, r13
        jne ijg_jdmarker_LBB11_58
        mov rdi, rbx
        mov r13, qword[rbp - 48]
        call qword[r13 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r13]
        mov r13, qword[r13 + 8]
ijg_jdmarker_LBB11_58:
        movzx eax, byte[r12]
        mov ecx, eax
        shr ecx, 4
        and eax, 15
        mov dword[r14 + 8], ecx
        mov dword[r14 + 12], eax
        dec r13
        je ijg_jdmarker_LBB11_60
        inc r12
        jmp ijg_jdmarker_LBB11_62
ijg_jdmarker_LBB11_60:
        mov rdi, rbx
        mov r13, qword[rbp - 48]
        call qword[r13 + 24]
        test eax, eax
        je ijg_jdmarker_LBB11_2
        mov r12, qword[r13]
        mov r13, qword[r13 + 8]
ijg_jdmarker_LBB11_62:
        movzx eax, byte[r12]
        mov dword[r14 + 16], eax
        mov rax, qword[rbx]
        mov ecx, dword[r14]
        mov dword[rax + 44], ecx
        mov ecx, dword[r14 + 8]
        mov dword[rax + 48], ecx
        mov ecx, dword[r14 + 12]
        mov dword[rax + 52], ecx
        mov ecx, dword[r14 + 16]
        mov dword[rax + 56], ecx
        mov dword[rax + 40], 103
        mov rdi, rbx
        push 1
        pop rsi
        call qword[rax + 8]
        inc r15d
        mov rdx, qword[rbp - 56]
        add rdx, 96
        jmp ijg_jdmarker_LBB11_43
ijg_jdmarker_LBB11_2:
        xor eax, eax
ijg_jdmarker_LBB11_64:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmarker_LBB11_63:
        mov rax, qword[rbx + 616]
        mov dword[rax + 28], 1
        mov rax, qword[rbp - 48]
        mov qword[rax], r12
        mov qword[rax + 8], r13
        push 1
        pop rax
        jmp ijg_jdmarker_LBB11_64
ijg_jdmarker_examine_app0:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov r15d, edx
        add r15, rcx
        cmp edx, 14
        jb ijg_jdmarker_LBB12_13
        cmp byte[r14], 74
        jne ijg_jdmarker_LBB12_26
        cmp byte[r14 + 1], 70
        jne ijg_jdmarker_LBB12_15
        cmp byte[r14 + 2], 73
        jne ijg_jdmarker_LBB12_15
        cmp byte[r14 + 3], 70
        jne ijg_jdmarker_LBB12_15
        cmp byte[r14 + 4], 0
        jne ijg_jdmarker_LBB12_15
        mov dword[rbx + 376], 1
        movzx ecx, byte[r14 + 5]
        mov byte[rbx + 380], cl
        movzx edx, byte[r14 + 6]
        mov byte[rbx + 381], dl
        mov al, byte[r14 + 7]
        mov byte[rbx + 382], al
        movzx esi, word[r14 + 8]
        rol si, 8
        mov word[rbx + 384], si
        movzx edi, word[r14 + 10]
        rol di, 8
        mov word[rbx + 386], di
        lea r8d, [rcx - 1]
        cmp r8b, 2
        jae ijg_jdmarker_LBB12_8
        shl edx, 8
        or edx, ecx
        movd xmm0, esi
        pinsrw xmm0, edi, 1
        movd xmm1, edx
        jmp ijg_jdmarker_LBB12_9
ijg_jdmarker_LBB12_13:
        cmp edx, 6
        jb ijg_jdmarker_LBB12_26
        cmp byte[r14], 74
        jne ijg_jdmarker_LBB12_26
ijg_jdmarker_LBB12_15:
        cmp byte[r14 + 1], 70
        jne ijg_jdmarker_LBB12_26
        cmp byte[r14 + 2], 88
        jne ijg_jdmarker_LBB12_26
        cmp byte[r14 + 3], 88
        jne ijg_jdmarker_LBB12_26
        cmp byte[r14 + 4], 0
        je ijg_jdmarker_LBB12_19
ijg_jdmarker_LBB12_26:
        mov rax, qword[rbx]
        mov dword[rax + 40], 79
ijg_jdmarker_LBB12_27:
        mov dword[rax + 44], r15d
ijg_jdmarker_LBB12_28:
        mov rax, qword[rbx]
        mov rax, qword[rax + 8]
        push 1
        pop rsi
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
ijg_jdmarker_LBB12_19:
        movzx ecx, byte[r14 + 5]
        mov rax, qword[rbx]
        cmp ecx, 19
        je ijg_jdmarker_LBB12_24
        cmp ecx, 17
        je ijg_jdmarker_LBB12_23
        cmp ecx, 16
        jne ijg_jdmarker_LBB12_25
        mov dword[rax + 40], 110
        jmp ijg_jdmarker_LBB12_27
ijg_jdmarker_LBB12_8:
        mov rax, qword[rbx]
        mov dword[rax + 40], 122
        mov dword[rax + 44], ecx
        movzx eax, byte[rbx + 381]
        mov rcx, qword[rbx]
        mov dword[rcx + 48], eax
        mov rax, qword[rbx]
        push -1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
        movd xmm1, dword[rbx + 380]
        movq xmm0, qword[rbx + 384]
        mov al, byte[rbx + 382]
ijg_jdmarker_LBB12_9:
        mov rcx, qword[rbx]
        pxor xmm2, xmm2
        punpcklbw xmm1, xmm2
        punpcklwd xmm1, xmm2
        punpcklwd xmm0, xmm2
        punpcklqdq xmm1, xmm0
        movdqu dqword[rcx + 44], xmm1
        movzx eax, al
        mov dword[rcx + 60], eax
        mov dword[rcx + 40], 89
        push 1
        pop rsi
        mov rdi, rbx
        call qword[rcx + 8]
        mov cl, byte[r14 + 12]
        mov al, byte[r14 + 13]
        mov edx, eax
        or dl, cl
        je ijg_jdmarker_LBB12_11
        mov rax, qword[rbx]
        mov dword[rax + 40], 92
        movzx ecx, byte[r14 + 12]
        mov dword[rax + 44], ecx
        movzx eax, byte[r14 + 13]
        mov rcx, qword[rbx]
        mov dword[rcx + 48], eax
        mov rax, qword[rbx]
        push 1
        pop rsi
        mov rdi, rbx
        call qword[rax + 8]
        mov cl, byte[r14 + 12]
        mov al, byte[r14 + 13]
ijg_jdmarker_LBB12_11:
        add r15, -14
        movzx ecx, cl
        movzx eax, al
        imul rax, rcx
        lea rax, [rax + 2*rax]
        cmp r15, rax
        jne ijg_jdmarker_LBB12_12
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmarker_LBB12_12:
        mov rax, qword[rbx]
        mov dword[rax + 40], 90
        jmp ijg_jdmarker_LBB12_27
ijg_jdmarker_LBB12_23:
        mov dword[rax + 40], 111
        jmp ijg_jdmarker_LBB12_27
ijg_jdmarker_LBB12_24:
        mov dword[rax + 40], 112
        jmp ijg_jdmarker_LBB12_27
ijg_jdmarker_LBB12_25:
        mov dword[rax + 40], 91
        movzx ecx, byte[r14 + 5]
        mov dword[rax + 44], ecx
        mov rax, qword[rbx]
        mov dword[rax + 48], r15d
        jmp ijg_jdmarker_LBB12_28
ijg_jdmarker_examine_app14:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp edx, 12
        jb ijg_jdmarker_LBB13_7
        cmp byte[rsi], 65
        jne ijg_jdmarker_LBB13_7
        cmp byte[rsi + 1], 100
        jne ijg_jdmarker_LBB13_7
        cmp byte[rsi + 2], 111
        jne ijg_jdmarker_LBB13_7
        cmp byte[rsi + 3], 98
        jne ijg_jdmarker_LBB13_7
        cmp byte[rsi + 4], 101
        jne ijg_jdmarker_LBB13_7
        movzx eax, word[rsi + 5]
        rol ax, 8
        movzx ecx, word[rsi + 7]
        movzx eax, ax
        rol cx, 8
        movzx ecx, cx
        movzx edx, word[rsi + 9]
        rol dx, 8
        movzx edx, dx
        movzx r14d, byte[rsi + 11]
        mov r8, qword[rbx]
        mov dword[r8 + 44], eax
        mov dword[r8 + 48], ecx
        mov dword[r8 + 52], edx
        mov dword[r8 + 56], r14d
        mov dword[r8 + 40], 78
        push 1
        pop rsi
        mov rdi, rbx
        call qword[r8 + 8]
        mov dword[rbx + 388], 1
        mov byte[rbx + 392], r14b
        pop rbx
        pop r14
        pop rbp
        ret
ijg_jdmarker_LBB13_7:
        mov rax, qword[rbx]
        mov dword[rax + 40], 80
        add edx, ecx
        mov dword[rax + 44], edx
        mov rax, qword[rbx]
        mov rax, qword[rax + 8]
        push 1
        pop rsi
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp rax
ijg_jdmarker_L_str:
        db 83,79,83,0
ijg_jdmarker_L_str_1:
        db 76,83,69,0
; Generated native x86-64 assembly.
jpeg_calc_output_dimensions:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov eax, dword[rdi + 36]
        cmp eax, 202
        je ijg_jdmaster_LBB0_2
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdmaster_LBB0_2:
        mov rdi, rbx
        call jpeg_core_output_dimensions
        mov eax, dword[rbx + 64]
        cmp eax, 7
        ja ijg_jdmaster_LBB0_9
        mov ecx, 204
        bt ecx, eax
        jae ijg_jdmaster_LBB0_6
        push 3
        jmp ijg_jdmaster_LBB0_5
ijg_jdmaster_LBB0_6:
        push 48
        pop rcx
        bt ecx, eax
        jae ijg_jdmaster_LBB0_8
        push 4
ijg_jdmaster_LBB0_5:
        pop rax
ijg_jdmaster_LBB0_10:
        mov dword[rbx + 144], eax
        cmp dword[rbx + 108], 0
        push 1
        pop r14
        cmovne eax, r14d
        mov dword[rbx + 148], eax
        mov rdi, rbx
        call ijg_jdmaster_use_merged_upsample
        test eax, eax
        je ijg_jdmaster_LBB0_12
        mov r14d, dword[rbx + 420]
ijg_jdmaster_LBB0_12:
        mov dword[rbx + 152], r14d
        pop rbx
        pop r14
        pop rbp
        ret
ijg_jdmaster_LBB0_8:
        cmp eax, 1
        je ijg_jdmaster_LBB0_10
ijg_jdmaster_LBB0_9:
        mov eax, dword[rbx + 56]
        jmp ijg_jdmaster_LBB0_10
ijg_jdmaster_use_merged_upsample:
        xor eax, eax
        cmp dword[rdi + 400], 0
        je ijg_jdmaster_LBB1_1
ijg_jdmaster_LBB1_19:
        ret
ijg_jdmaster_LBB1_1:
        mov ecx, dword[rdi + 60]
        or ecx, 4
        cmp ecx, 7
        jne ijg_jdmaster_LBB1_19
        cmp dword[rdi + 56], 3
        jne ijg_jdmaster_LBB1_19
        cmp dword[rdi + 64], 2
        jne ijg_jdmaster_LBB1_19
        cmp dword[rdi + 144], 3
        jne ijg_jdmaster_LBB1_19
        cmp dword[rdi + 396], 0
        jne ijg_jdmaster_LBB1_19
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 304]
        cmp dword[rcx + 8], 2
        jne ijg_jdmaster_LBB1_18
        cmp dword[rcx + 104], 1
        jne ijg_jdmaster_LBB1_18
        cmp dword[rcx + 200], 1
        jne ijg_jdmaster_LBB1_18
        cmp dword[rcx + 12], 2
        jg ijg_jdmaster_LBB1_18
        cmp dword[rcx + 108], 1
        jne ijg_jdmaster_LBB1_18
        cmp dword[rcx + 204], 1
        jne ijg_jdmaster_LBB1_18
        mov edx, dword[rcx + 36]
        cmp edx, dword[rdi + 424]
        jne ijg_jdmaster_LBB1_18
        cmp dword[rcx + 132], edx
        jne ijg_jdmaster_LBB1_18
        cmp dword[rcx + 228], edx
        jne ijg_jdmaster_LBB1_18
        mov edx, dword[rcx + 40]
        cmp edx, dword[rdi + 428]
        jne ijg_jdmaster_LBB1_18
        cmp dword[rcx + 136], edx
        jne ijg_jdmaster_LBB1_18
        xor eax, eax
        cmp dword[rcx + 232], edx
        sete al
ijg_jdmaster_LBB1_18:
        pop rbp
        ret
jpeg_new_colormap:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14, qword[rdi + 576]
        mov eax, dword[rdi + 36]
        cmp eax, 207
        je ijg_jdmaster_LBB2_2
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 21
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdmaster_LBB2_2:
        cmp dword[rbx + 108], 0
        je ijg_jdmaster_LBB2_6
        cmp dword[rbx + 128], 0
        je ijg_jdmaster_LBB2_6
        cmp qword[rbx + 160], 0
        je ijg_jdmaster_LBB2_6
        mov rax, qword[r14 + 40]
        mov qword[rbx + 656], rax
        mov rdi, rbx
        call qword[rax + 24]
        and dword[r14 + 16], 0
        pop rbx
        pop r14
        pop rbp
        ret
ijg_jdmaster_LBB2_6:
        mov rax, qword[rbx]
        mov dword[rax + 40], 47
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp qword[rax]
jinit_master_decompress:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop rsi
        push 48
        pop rdx
        call qword[rax]
        mov r14, rax
        mov qword[rbx + 576], rax
        lea rax, [ijg_jdmaster_prepare_for_output_pass]
        mov qword[r14], rax
        lea rax, [ijg_jdmaster_finish_output_pass]
        mov qword[r14 + 8], rax
        and dword[r14 + 16], 0
        mov eax, dword[rbx + 296]
        cmp eax, 8
        je ijg_jdmaster_LBB3_2
        mov rcx, qword[rbx]
        mov dword[rcx + 40], 16
        mov dword[rcx + 44], eax
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jdmaster_LBB3_2:
        mov rdi, rbx
        call jpeg_calc_output_dimensions
        mov rax, qword[rbx + 8]
        push 1
        pop r15
        mov edx, 1280
        mov rdi, rbx
        mov esi, r15d
        call qword[rax]
        mov r12, rax
        xor r13d, r13d
        mov edx, 512
        mov rdi, rax
        xor esi, esi
        call memset
        mov rax, r12
        add rax, 512
        mov qword[rbx + 440], rax
ijg_jdmaster_LBB3_3:
        cmp r13, 256
        je ijg_jdmaster_LBB3_4
        mov byte[rax + r13], r13b
        inc r13
        jmp ijg_jdmaster_LBB3_3
ijg_jdmaster_LBB3_4:
        xor eax, eax
ijg_jdmaster_LBB3_5:
        cmp rax, 512
        je ijg_jdmaster_LBB3_7
        mov byte[r12 + rax + 768], -1
        inc rax
        jmp ijg_jdmaster_LBB3_5
ijg_jdmaster_LBB3_7:
        cmp dword[rbx + 140], 0
        je ijg_jdmaster_LBB3_10
        mov eax, dword[rbx + 136]
        test eax, eax
        je ijg_jdmaster_LBB3_10
        mov ecx, dword[rbx + 144]
        test ecx, ecx
        jg ijg_jdmaster_LBB3_11
ijg_jdmaster_LBB3_10:
        mov rax, qword[rbx]
        mov dword[rax + 40], 33
        mov rdi, rbx
        call qword[rax]
        mov eax, dword[rbx + 136]
        mov ecx, dword[rbx + 144]
ijg_jdmaster_LBB3_11:
        mov eax, eax
        movsxd rcx, ecx
        imul rcx, rax
        shr rcx, 32
        je ijg_jdmaster_LBB3_13
        mov rax, qword[rbx]
        mov dword[rax + 40], 72
        mov rdi, rbx
        call qword[rax]
ijg_jdmaster_LBB3_13:
        and dword[r14 + 24], 0
        mov rdi, rbx
        call ijg_jdmaster_use_merged_upsample
        mov dword[r14 + 28], eax
        xorps xmm0, xmm0
        movups dqword[r14 + 32], xmm0
        cmp dword[rbx + 108], 0
        je ijg_jdmaster_LBB3_14
        cmp dword[rbx + 88], 0
        jne ijg_jdmaster_LBB3_17
        and qword[rbx + 124], 0
        and dword[rbx + 132], 0
ijg_jdmaster_LBB3_17:
        cmp dword[rbx + 92], 0
        je ijg_jdmaster_LBB3_19
        mov rax, qword[rbx]
        mov dword[rax + 40], 48
        mov rdi, rbx
        call qword[rax]
ijg_jdmaster_LBB3_19:
        cmp dword[rbx + 144], 3
        jne ijg_jdmaster_LBB3_20
        cmp qword[rbx + 160], 0
        je ijg_jdmaster_LBB3_23
        mov dword[rbx + 128], 1
        jmp ijg_jdmaster_LBB3_26
ijg_jdmaster_LBB3_14:
        and qword[rbx + 124], 0
        and dword[rbx + 132], 0
        jmp ijg_jdmaster_LBB3_31
ijg_jdmaster_LBB3_20:
        mov qword[rbx + 124], 1
        and dword[rbx + 132], 0
        and qword[rbx + 160], 0
ijg_jdmaster_LBB3_26:
        cmp dword[rbx + 124], 0
        je ijg_jdmaster_LBB3_28
        mov rax, qword[rbx]
        mov dword[rax + 40], 49
        mov rdi, rbx
        call qword[rax]
ijg_jdmaster_LBB3_28:
        cmp dword[rbx + 132], 0
        jne ijg_jdmaster_LBB3_30
        cmp dword[rbx + 128], 0
        je ijg_jdmaster_LBB3_31
ijg_jdmaster_LBB3_30:
        mov rax, qword[rbx]
        mov dword[rax + 40], 49
        mov rdi, rbx
        call qword[rax]
ijg_jdmaster_LBB3_31:
        cmp dword[rbx + 92], 0
        jne ijg_jdmaster_LBB3_36
        cmp dword[r14 + 28], 0
        je ijg_jdmaster_LBB3_34
        mov rdi, rbx
        call jinit_merged_upsampler
        jmp ijg_jdmaster_LBB3_35
ijg_jdmaster_LBB3_34:
        mov rdi, rbx
        call jinit_color_deconverter
        mov rdi, rbx
        call jinit_upsampler
ijg_jdmaster_LBB3_35:
        mov esi, dword[rbx + 132]
        mov rdi, rbx
        call jinit_d_post_controller
ijg_jdmaster_LBB3_36:
        mov rdi, rbx
        call jinit_inverse_dct
        cmp dword[rbx + 320], 0
        je ijg_jdmaster_LBB3_38
        mov rdi, rbx
        call jinit_arith_decoder
        jmp ijg_jdmaster_LBB3_39
ijg_jdmaster_LBB3_38:
        mov rdi, rbx
        call jinit_huff_decoder
ijg_jdmaster_LBB3_39:
        mov rax, qword[rbx + 608]
        cmp dword[rax + 32], 0
        jne ijg_jdmaster_LBB3_41
        xor r15d, r15d
        cmp dword[rbx + 88], 0
        setne r15b
ijg_jdmaster_LBB3_41:
        mov rdi, rbx
        mov esi, r15d
        call jinit_d_coef_controller
        cmp dword[rbx + 92], 0
        jne ijg_jdmaster_LBB3_43
        mov rdi, rbx
        xor esi, esi
        call jinit_d_main_controller
ijg_jdmaster_LBB3_43:
        mov rax, qword[rbx + 8]
        mov rdi, rbx
        call qword[rax + 48]
        mov rax, qword[rbx + 608]
        mov rdi, rbx
        call qword[rax + 16]
        mov rax, qword[rbx + 16]
        test rax, rax
        je ijg_jdmaster_LBB3_47
        cmp dword[rbx + 88], 0
        jne ijg_jdmaster_LBB3_47
        mov rcx, qword[rbx + 608]
        cmp dword[rcx + 32], 0
        je ijg_jdmaster_LBB3_47
        cmp dword[rbx + 316], 0
        mov ecx, dword[rbx + 56]
        lea edx, [rcx + 2*rcx + 2]
        cmove edx, ecx
        and qword[rax + 8], 0
        mov ecx, dword[rbx + 432]
        movsxd rdx, edx
        imul rdx, rcx
        mov qword[rax + 16], rdx
        and dword[rax + 24], 0
        cmp dword[rbx + 132], 1
        push 3
        pop rcx
        sbb ecx, 0
        mov dword[rax + 28], ecx
        inc dword[r14 + 24]
ijg_jdmaster_LBB3_47:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmaster_LBB3_23:
        cmp dword[rbx + 116], 0
        je ijg_jdmaster_LBB3_25
        mov dword[rbx + 132], 1
        jmp ijg_jdmaster_LBB3_26
ijg_jdmaster_LBB3_25:
        mov dword[rbx + 124], 1
        jmp ijg_jdmaster_LBB3_26
ijg_jdmaster_prepare_for_output_pass:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14, qword[rdi + 576]
        cmp dword[r14 + 16], 0
        je ijg_jdmaster_LBB4_2
        mov rax, qword[rbx]
        mov dword[rax + 40], 49
        mov rdi, rbx
        call qword[rax]
        jmp ijg_jdmaster_LBB4_16
ijg_jdmaster_LBB4_2:
        cmp dword[rbx + 108], 0
        je ijg_jdmaster_LBB4_10
        cmp qword[rbx + 160], 0
        je ijg_jdmaster_LBB4_4
ijg_jdmaster_LBB4_10:
        mov rax, qword[rbx + 632]
        mov rdi, rbx
        call qword[rax]
        mov rax, qword[rbx + 592]
        mov rdi, rbx
        call qword[rax + 16]
        cmp dword[rbx + 92], 0
        jne ijg_jdmaster_LBB4_16
        cmp dword[r14 + 28], 0
        jne ijg_jdmaster_LBB4_13
        mov rax, qword[rbx + 648]
        mov rdi, rbx
        call qword[rax]
ijg_jdmaster_LBB4_13:
        mov rax, qword[rbx + 640]
        mov rdi, rbx
        call qword[rax]
        cmp dword[rbx + 108], 0
        je ijg_jdmaster_LBB4_15
        mov rax, qword[rbx + 656]
        mov esi, dword[r14 + 16]
        mov rdi, rbx
        call qword[rax]
ijg_jdmaster_LBB4_15:
        mov rax, qword[rbx + 600]
        xor ecx, ecx
        cmp dword[r14 + 16], 0
        setne cl
        lea esi, [rcx + 2*rcx]
        mov rdi, rbx
        call qword[rax]
        mov rax, qword[rbx + 584]
        mov rdi, rbx
        xor esi, esi
        call qword[rax]
ijg_jdmaster_LBB4_16:
        mov rax, qword[rbx + 16]
        test rax, rax
        je ijg_jdmaster_LBB4_20
        mov ecx, dword[r14 + 24]
        mov dword[rax + 24], ecx
        cmp dword[r14 + 16], 1
        sbb ecx, 0
        add ecx, 2
        mov dword[rax + 28], ecx
        cmp dword[rbx + 88], 0
        je ijg_jdmaster_LBB4_20
        mov rdx, qword[rbx + 608]
        cmp dword[rdx + 36], 0
        jne ijg_jdmaster_LBB4_20
        cmp dword[rbx + 132], 1
        sbb ecx, 0
        add ecx, 2
        mov dword[rax + 28], ecx
ijg_jdmaster_LBB4_20:
        pop rbx
        pop r14
        pop rbp
        ret
ijg_jdmaster_LBB4_4:
        cmp dword[rbx + 116], 0
        je ijg_jdmaster_LBB4_7
        cmp dword[rbx + 132], 0
        je ijg_jdmaster_LBB4_7
        mov rax, qword[r14 + 40]
        mov qword[rbx + 656], rax
        mov dword[r14 + 16], 1
        jmp ijg_jdmaster_LBB4_10
ijg_jdmaster_LBB4_7:
        cmp dword[rbx + 124], 0
        je ijg_jdmaster_LBB4_9
        mov rax, qword[r14 + 32]
        mov qword[rbx + 656], rax
        jmp ijg_jdmaster_LBB4_10
ijg_jdmaster_LBB4_9:
        mov rax, qword[rbx]
        mov dword[rax + 40], 47
        mov rdi, rbx
        call qword[rax]
        jmp ijg_jdmaster_LBB4_10
ijg_jdmaster_finish_output_pass:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[rdi + 576]
        cmp dword[rdi + 108], 0
        je ijg_jdmaster_LBB5_2
        mov rax, qword[rdi + 656]
        call qword[rax + 16]
ijg_jdmaster_LBB5_2:
        inc dword[rbx + 24]
        add rsp, 8
        pop rbx
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_merged_upsampler:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop rsi
        push 88
        pop rdx
        call qword[rax]
        mov r14, rax
        mov qword[rbx + 640], rax
        lea rax, [ijg_jdmerge_start_pass_merged_upsample]
        mov qword[r14], rax
        and dword[r14 + 16], 0
        mov eax, dword[rbx + 144]
        imul eax, dword[rbx + 136]
        mov dword[r14 + 76], eax
        cmp dword[rbx + 420], 2
        jne ijg_jdmerge_LBB0_2
        lea rcx, [ijg_jdmerge_merged_2v_upsample]
        mov qword[r14 + 8], rcx
        lea rcx, [ijg_jdmerge_h2v2_merged_upsample]
        mov qword[r14 + 24], rcx
        mov rcx, qword[rbx + 8]
        mov edx, eax
        push 1
        pop rsi
        mov rdi, rbx
        call qword[rcx + 8]
        jmp ijg_jdmerge_LBB0_3
ijg_jdmerge_LBB0_2:
        lea rax, [ijg_jdmerge_merged_1v_upsample]
        mov qword[r14 + 8], rax
        lea rax, [ijg_jdmerge_h2v1_merged_upsample]
        mov qword[r14 + 24], rax
        xor eax, eax
ijg_jdmerge_LBB0_3:
        mov qword[r14 + 64], rax
        mov r15d, dword[rbx + 60]
        mov r12, qword[rbx + 640]
        mov rax, qword[rbx + 8]
        push 1
        pop r14
        mov edx, 1024
        mov rdi, rbx
        mov esi, r14d
        call qword[rax]
        mov qword[r12 + 32], rax
        mov rax, qword[rbx + 8]
        mov edx, 1024
        mov rdi, rbx
        mov esi, r14d
        call qword[rax]
        mov qword[r12 + 40], rax
        mov rax, qword[rbx + 8]
        mov edx, 2048
        mov rdi, rbx
        mov esi, r14d
        call qword[rax]
        mov qword[r12 + 48], rax
        mov rax, qword[rbx + 8]
        mov edx, 2048
        mov rdi, rbx
        mov esi, r14d
        call qword[rax]
        mov qword[r12 + 56], rax
        mov rcx, qword[r12 + 32]
        mov rdx, qword[r12 + 40]
        mov rsi, qword[r12 + 48]
        cmp r15d, 7
        jne ijg_jdmerge_LBB0_4
        mov edi, 5806464
        mov r8d, 11981184
        mov r9, -29696512
        mov r10, -23488896
        xor r11d, r11d
ijg_jdmerge_LBB0_8:
        cmp r11, 1024
        je ijg_jdmerge_LBB0_10
        mov rbx, r10
        shr rbx, 16
        mov dword[rcx + r11], ebx
        mov rbx, r9
        shr rbx, 16
        mov dword[rdx + r11], ebx
        mov qword[rsi + 2*r11], r8
        mov qword[rax + 2*r11], rdi
        add r11, 4
        add rdi, -45107
        add r8, -93603
        add r9, 232260
        add r10, 183763
        jmp ijg_jdmerge_LBB0_8
ijg_jdmerge_LBB0_4:
        mov edi, 2919552
        mov r8d, 5990656
        mov r9, -14831872
        mov r10, -11728000
        xor r11d, r11d
ijg_jdmerge_LBB0_5:
        cmp r11, 1024
        je ijg_jdmerge_LBB0_10
        mov rbx, r10
        shr rbx, 16
        mov dword[rcx + r11], ebx
        mov rbx, r9
        shr rbx, 16
        mov dword[rdx + r11], ebx
        mov qword[rsi + 2*r11], r8
        mov qword[rax + 2*r11], rdi
        add r11, 4
        add rdi, -22553
        add r8, -46802
        add r9, 116130
        add r10, 91881
        jmp ijg_jdmerge_LBB0_5
ijg_jdmerge_LBB0_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmerge_start_pass_merged_upsample:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 640]
        and dword[rax + 72], 0
        mov ecx, dword[rdi + 140]
        mov dword[rax + 80], ecx
        pop rbp
        ret
ijg_jdmerge_merged_2v_upsample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r14, r9
        mov rbx, rdx
        mov r12, qword[rdi + 640]
        cmp dword[r12 + 72], 0
        je ijg_jdmerge_LBB2_2
        lea rdi, [r12 + 64]
        mov eax, dword[r14]
        lea rdx, [r8 + 8*rax]
        mov r9d, dword[r12 + 76]
        push 1
        pop r15
        xor esi, esi
        xor ecx, ecx
        mov r8d, r15d
        call jcopy_sample_rows
        and dword[r12 + 72], 0
        jmp ijg_jdmerge_LBB2_6
ijg_jdmerge_LBB2_2:
        mov ecx, dword[rbp + 16]
        mov edx, dword[r12 + 80]
        mov eax, dword[r14]
        sub ecx, eax
        cmp edx, ecx
        cmovb ecx, edx
        mov rdx, qword[r8 + 8*rax]
        mov qword[rbp - 48], rdx
        cmp ecx, 2
        push 2
        pop r15
        cmovb r15d, ecx
        jb ijg_jdmerge_LBB2_4
        inc eax
        mov rax, qword[r8 + 8*rax]
        jmp ijg_jdmerge_LBB2_5
ijg_jdmerge_LBB2_4:
        mov rax, qword[r12 + 64]
        mov dword[r12 + 72], 1
ijg_jdmerge_LBB2_5:
        lea rcx, [rbp - 48]
        mov qword[rcx + 8], rax
        mov edx, dword[rbx]
        call qword[r12 + 24]
ijg_jdmerge_LBB2_6:
        add dword[r14], r15d
        sub dword[r12 + 80], r15d
        cmp dword[r12 + 72], 0
        jne ijg_jdmerge_LBB2_8
        inc dword[rbx]
ijg_jdmerge_LBB2_8:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmerge_h2v2_merged_upsample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 48
        mov r10, rdi
        mov rdi, qword[rdi + 640]
        mov rax, qword[r10 + 440]
        mov r8, qword[rdi + 32]
        mov qword[rbp - 72], r8
        mov r8, qword[rdi + 40]
        mov qword[rbp - 80], r8
        mov r8, qword[rdi + 48]
        mov qword[rbp - 56], r8
        mov rdi, qword[rdi + 56]
        mov qword[rbp - 64], rdi
        lea edi, [rdx + rdx]
        mov r8, qword[rsi]
        mov r9, qword[rsi + 8]
        mov r15, qword[r8 + 8*rdi]
        mov r8, qword[r8 + 8*rdi + 8]
        mov edx, edx
        mov rdi, qword[r9 + 8*rdx]
        mov qword[rbp - 48], rdi
        mov rsi, qword[rsi + 16]
        mov r13, qword[rsi + 8*rdx]
        mov rsi, qword[rcx]
        mov rcx, qword[rcx + 8]
        mov qword[rbp - 88], r10
        mov r9d, dword[r10 + 136]
        shr r9d, 1
        xor ebx, ebx
        xor edx, edx
ijg_jdmerge_LBB3_1:
        cmp r9d, ebx
        je ijg_jdmerge_LBB3_3
        mov rdi, qword[rbp - 48]
        movzx r10d, byte[rdi + rbx]
        movzx r11d, byte[r13 + rbx]
        mov rdi, qword[rbp - 72]
        movsxd rdi, dword[rdi + 4*r11]
        mov r14, qword[rbp - 56]
        mov r11, qword[r14 + 8*r11]
        mov r14, qword[rbp - 64]
        add r11, qword[r14 + 8*r10]
        shr r11, 16
        mov r14, qword[rbp - 80]
        movsxd r10, dword[r14 + 4*r10]
        movzx r14d, byte[r15 + 2*rbx]
        lea r12, [rdi + r14]
        mov r12b, byte[rax + r12]
        mov byte[rsi + rdx], r12b
        movsxd r11, r11d
        lea r12, [r14 + r11]
        mov r12b, byte[rax + r12]
        mov byte[rsi + rdx + 1], r12b
        add r14, r10
        mov r14b, byte[rax + r14]
        mov byte[rsi + rdx + 2], r14b
        movzx r14d, byte[r15 + 2*rbx + 1]
        lea r12, [rdi + r14]
        mov r12b, byte[rax + r12]
        mov byte[rsi + rdx + 3], r12b
        lea r12, [r14 + r11]
        mov r12b, byte[rax + r12]
        mov byte[rsi + rdx + 4], r12b
        add r14, r10
        mov r14b, byte[rax + r14]
        mov byte[rsi + rdx + 5], r14b
        movzx r14d, byte[r8 + 2*rbx]
        lea r12, [rdi + r14]
        mov r12b, byte[rax + r12]
        mov byte[rcx + rdx], r12b
        lea r12, [r14 + r11]
        mov r12b, byte[rax + r12]
        mov byte[rcx + rdx + 1], r12b
        add r14, r10
        mov r14b, byte[rax + r14]
        mov byte[rcx + rdx + 2], r14b
        movzx r14d, byte[r8 + 2*rbx + 1]
        add rdi, r14
        add r11, r14
        add r10, r14
        mov dil, byte[rax + rdi]
        mov byte[rcx + rdx + 3], dil
        mov dil, byte[rax + r11]
        mov byte[rcx + rdx + 4], dil
        mov dil, byte[rax + r10]
        mov byte[rcx + rdx + 5], dil
        add rdx, 6
        inc rbx
        jmp ijg_jdmerge_LBB3_1
ijg_jdmerge_LBB3_3:
        mov rdi, qword[rbp - 88]
        test byte[rdi + 136], 1
        je ijg_jdmerge_LBB3_5
        mov rdi, qword[rbp - 48]
        movzx edi, byte[rdi + rbx]
        movzx r9d, byte[r13 + rbx]
        mov r10, qword[rbp - 56]
        mov r10, qword[r10 + 8*r9]
        mov r11, qword[rbp - 64]
        add r10, qword[r11 + 8*rdi]
        mov r11, qword[rbp - 72]
        movsxd r9, dword[r11 + 4*r9]
        shr r10, 16
        mov r11, qword[rbp - 80]
        movsxd rdi, dword[r11 + 4*rdi]
        movzx r11d, byte[r15 + 2*rbx]
        lea r14, [r9 + r11]
        mov r14b, byte[rax + r14]
        mov byte[rsi + rdx], r14b
        movsxd r10, r10d
        lea r14, [r11 + r10]
        mov r14b, byte[rax + r14]
        mov byte[rsi + rdx + 1], r14b
        add r11, rdi
        mov r11b, byte[rax + r11]
        mov byte[rsi + rdx + 2], r11b
        movzx esi, byte[r8 + 2*rbx]
        add r9, rsi
        mov r8b, byte[rax + r9]
        mov byte[rcx + rdx], r8b
        add r10, rsi
        mov r8b, byte[rax + r10]
        mov byte[rcx + rdx + 1], r8b
        add rdi, rsi
        mov al, byte[rax + rdi]
        mov byte[rcx + rdx + 2], al
ijg_jdmerge_LBB3_5:
        add rsp, 48
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdmerge_merged_1v_upsample:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, r9
        mov r14, rdx
        mov rax, qword[rdi + 640]
        mov edx, dword[rdx]
        mov ecx, dword[r9]
        lea rcx, [r8 + 8*rcx]
        call qword[rax + 24]
        inc dword[rbx]
        inc dword[r14]
        pop rbx
        pop r14
        pop rbp
        ret
ijg_jdmerge_h2v1_merged_upsample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r8, rdi
        mov r9, qword[rdi + 640]
        mov rax, qword[rdi + 440]
        mov r10, qword[r9 + 32]
        mov rdi, qword[r9 + 40]
        mov qword[rbp - 56], rdi
        mov r11, qword[r9 + 48]
        mov rdi, qword[r9 + 56]
        mov qword[rbp - 48], rdi
        mov r14d, edx
        mov rdx, qword[rsi]
        mov rbx, qword[rsi + 8]
        mov rdx, qword[rdx + 8*r14]
        mov rbx, qword[rbx + 8*r14]
        mov rsi, qword[rsi + 16]
        mov r14, qword[rsi + 8*r14]
        mov rcx, qword[rcx]
        mov qword[rbp - 64], r8
        mov r15d, dword[r8 + 136]
        shr r15d, 1
        xor esi, esi
ijg_jdmerge_LBB5_1:
        cmp r15d, esi
        je ijg_jdmerge_LBB5_3
        movzx r13d, byte[rbx + rsi]
        movzx r8d, byte[r14 + rsi]
        movsxd r12, dword[r10 + 4*r8]
        mov r8, qword[r11 + 8*r8]
        mov rdi, qword[rbp - 48]
        add r8, qword[rdi + 8*r13]
        shr r8, 16
        mov rdi, qword[rbp - 56]
        movsxd r13, dword[rdi + 4*r13]
        movzx edi, byte[rdx + 2*rsi]
        lea r9, [r12 + rdi]
        mov r9b, byte[rax + r9]
        mov byte[rcx], r9b
        movsxd r8, r8d
        lea r9, [rdi + r8]
        mov r9b, byte[rax + r9]
        mov byte[rcx + 1], r9b
        add rdi, r13
        mov dil, byte[rax + rdi]
        mov byte[rcx + 2], dil
        movzx edi, byte[rdx + 2*rsi + 1]
        add r12, rdi
        add r8, rdi
        add r13, rdi
        mov dil, byte[rax + r12]
        mov byte[rcx + 3], dil
        mov dil, byte[rax + r8]
        mov byte[rcx + 4], dil
        mov dil, byte[rax + r13]
        mov byte[rcx + 5], dil
        add rcx, 6
        inc rsi
        jmp ijg_jdmerge_LBB5_1
ijg_jdmerge_LBB5_3:
        mov rdi, qword[rbp - 64]
        test byte[rdi + 136], 1
        je ijg_jdmerge_LBB5_5
        movzx edi, byte[rbx + rsi]
        movzx r8d, byte[r14 + rsi]
        movsxd r9, dword[r10 + 4*r8]
        mov r8, qword[r11 + 8*r8]
        mov r10, qword[rbp - 48]
        add r8, qword[r10 + 8*rdi]
        shr r8, 16
        mov r10, qword[rbp - 56]
        movsxd rdi, dword[r10 + 4*rdi]
        movzx edx, byte[rdx + 2*rsi]
        add r9, rdx
        mov sil, byte[rax + r9]
        mov byte[rcx], sil
        movsxd rsi, r8d
        add rsi, rdx
        mov sil, byte[rax + rsi]
        mov byte[rcx + 1], sil
        add rdi, rdx
        mov al, byte[rax + rdi]
        mov byte[rcx + 2], al
ijg_jdmerge_LBB5_5:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_d_post_controller:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, esi
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop rsi
        push 48
        pop rdx
        call qword[rax]
        mov r14, rax
        mov qword[rbx + 600], rax
        lea rax, [ijg_jdpostct_start_pass_dpost]
        mov qword[r14], rax
        xorps xmm0, xmm0
        movups dqword[r14 + 16], xmm0
        cmp dword[rbx + 108], 0
        je ijg_jdpostct_LBB0_3
        mov ecx, dword[rbx + 420]
        mov dword[r14 + 32], ecx
        test r15d, r15d
        je ijg_jdpostct_LBB0_2
        mov rax, qword[rbx]
        mov dword[rax + 40], 3
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp qword[rax]
ijg_jdpostct_LBB0_2:
        mov rax, qword[rbx + 8]
        mov edx, dword[rbx + 144]
        imul edx, dword[rbx + 136]
        push 1
        pop rsi
        mov rdi, rbx
        call qword[rax + 16]
        mov qword[r14 + 24], rax
ijg_jdpostct_LBB0_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdpostct_start_pass_dpost:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[rdi + 600]
        test esi, esi
        je ijg_jdpostct_LBB1_1
        mov rax, qword[rdi]
        mov dword[rax + 40], 3
        call qword[rax]
ijg_jdpostct_LBB1_6:
        and qword[rbx + 36], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
ijg_jdpostct_LBB1_1:
        cmp dword[rdi + 108], 0
        je ijg_jdpostct_LBB1_4
        lea rax, [ijg_jdpostct_post_process_1pass]
        mov qword[rbx + 8], rax
        cmp qword[rbx + 24], 0
        jne ijg_jdpostct_LBB1_6
        mov rax, qword[rdi + 8]
        mov rsi, qword[rbx + 16]
        mov ecx, dword[rbx + 32]
        push 1
        pop r8
        xor edx, edx
        call qword[rax + 56]
        mov qword[rbx + 24], rax
        jmp ijg_jdpostct_LBB1_6
ijg_jdpostct_LBB1_4:
        mov rax, qword[rdi + 640]
        mov rax, qword[rax + 8]
        mov qword[rbx + 8], rax
        jmp ijg_jdpostct_LBB1_6
ijg_jdpostct_post_process_1pass:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, r9
        mov r14, r8
        mov r15, rdi
        mov eax, dword[rbp + 16]
        mov r13, qword[rdi + 600]
        sub eax, dword[r9]
        mov edi, dword[r13 + 32]
        cmp eax, edi
        cmovae eax, edi
        lea r12, [rbp - 44]
        and dword[r12], 0
        mov r10, qword[r15 + 640]
        mov r8, qword[r13 + 24]
        mov dword[rsp], eax
        mov rdi, r15
        mov r9, r12
        call qword[r10 + 8]
        mov rax, qword[r15 + 656]
        mov rsi, qword[r13 + 24]
        mov ecx, dword[rbx]
        lea rdx, [r14 + 8*rcx]
        mov ecx, dword[r12]
        mov rdi, r15
        call qword[rax + 8]
        mov eax, dword[r12]
        add dword[rbx], eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_upsampler:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        push 1
        pop rsi
        mov edx, 256
        call qword[rax]
        mov r14, rax
        mov qword[rbx + 640], rax
        lea rax, [ijg_jdsample_start_pass_upsample]
        mov qword[r14], rax
        lea rax, [ijg_jdsample_sep_upsample]
        mov qword[r14 + 8], rax
        and dword[r14 + 16], 0
        cmp dword[rbx + 400], 0
        je ijg_jdsample_LBB0_2
        mov rax, qword[rbx]
        mov dword[rax + 40], 26
        mov rdi, rbx
        call qword[rax]
ijg_jdsample_LBB0_2:
        mov r12, qword[rbx + 304]
        lea r13, [r14 + 104]
        mov rax, r14
        add rax, 24
        mov qword[rbp - 48], rax
        add r12, 52
        xor r15d, r15d
        lea r9, [ijg_jdsample_noop_upsample]
        mov qword[rbp - 56], r14
ijg_jdsample_LBB0_3:
        movsxd rax, dword[rbx + 56]
        cmp r15, rax
        jge ijg_jdsample_LBB0_20
        mov eax, dword[r12 - 16]
        mov ecx, dword[r12 - 12]
        imul eax, dword[r12 - 44]
        cdq
        idiv dword[rbx + 424]
        mov esi, eax
        imul ecx, dword[r12 - 40]
        mov eax, ecx
        cdq
        idiv dword[rbx + 428]
        mov ecx, eax
        mov eax, dword[rbx + 416]
        mov edi, dword[rbx + 420]
        mov dword[r14 + 4*r15 + 192], ecx
        cmp dword[r12], 0
        mov r8, r13
        mov rdx, r9
        je ijg_jdsample_LBB0_18
        cmp esi, eax
        jne ijg_jdsample_LBB0_7
        mov r8, r13
        lea rdx, [ijg_jdsample_fullsize_upsample]
        cmp ecx, edi
        je ijg_jdsample_LBB0_18
ijg_jdsample_LBB0_7:
        lea edx, [rsi + rsi]
        cmp edx, eax
        jne ijg_jdsample_LBB0_11
        cmp ecx, edi
        jne ijg_jdsample_LBB0_11
        lea rax, [ijg_jdsample_h2v1_upsample]
        jmp ijg_jdsample_LBB0_10
ijg_jdsample_LBB0_11:
        cmp edx, eax
        jne ijg_jdsample_LBB0_14
        lea edx, [rcx + rcx]
        cmp edx, edi
        jne ijg_jdsample_LBB0_14
        lea rax, [ijg_jdsample_h2v2_upsample]
ijg_jdsample_LBB0_10:
        mov qword[r14 + 8*r15 + 104], rax
        jmp ijg_jdsample_LBB0_17
ijg_jdsample_LBB0_14:
        cdq
        idiv esi
        test edx, edx
        jne ijg_jdsample_LBB0_16
        mov esi, eax
        mov eax, edi
        cdq
        idiv ecx
        test edx, edx
        je ijg_jdsample_LBB0_19
ijg_jdsample_LBB0_16:
        mov rax, qword[rbx]
        mov dword[rax + 40], 39
        mov rdi, rbx
        call qword[rax]
ijg_jdsample_LBB0_17:
        mov rax, qword[rbx + 8]
        mov r14, qword[rax + 16]
        mov edi, dword[rbx + 136]
        movsxd rsi, dword[rbx + 416]
        call jround_up
        mov ecx, dword[rbx + 420]
        mov rdi, rbx
        push 1
        pop rsi
        mov edx, eax
        call r14
        mov rdx, rax
        mov r8, qword[rbp - 48]
        mov r14, qword[rbp - 56]
        lea r9, [ijg_jdsample_noop_upsample]
ijg_jdsample_LBB0_18:
        mov qword[r8 + 8*r15], rdx
        inc r15
        add r12, 96
        jmp ijg_jdsample_LBB0_3
ijg_jdsample_LBB0_19:
        lea rcx, [ijg_jdsample_int_upsample]
        mov qword[r14 + 8*r15 + 104], rcx
        mov byte[r14 + r15 + 232], sil
        mov byte[r14 + r15 + 242], al
        jmp ijg_jdsample_LBB0_17
ijg_jdsample_LBB0_20:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdsample_start_pass_upsample:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 640]
        mov ecx, dword[rdi + 420]
        mov dword[rax + 184], ecx
        mov ecx, dword[rdi + 140]
        mov dword[rax + 188], ecx
        pop rbp
        ret
ijg_jdsample_sep_upsample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15, r9
        mov qword[rbp - 48], rdx
        mov qword[rbp - 72], rsi
        mov r14, rdi
        mov r12d, dword[rbp + 16]
        mov rbx, qword[rdi + 640]
        mov edx, dword[rbx + 184]
        mov eax, dword[rdi + 420]
        cmp edx, eax
        jl ijg_jdsample_LBB2_5
        mov qword[rbp - 56], r8
        mov qword[rbp - 64], r15
        mov r15, qword[r14 + 304]
        lea r12, [rbx + 24]
        xor r13d, r13d
ijg_jdsample_LBB2_2:
        movsxd rax, dword[r14 + 56]
        cmp r13, rax
        jge ijg_jdsample_LBB2_4
        mov edx, dword[rbx + 4*r13 + 192]
        mov rax, qword[rbp - 48]
        imul edx, dword[rax]
        shl rdx, 3
        mov rax, qword[rbp - 72]
        add rdx, qword[rax + 8*r13]
        mov rdi, r14
        mov rsi, r15
        mov rcx, r12
        call qword[rbx + 8*r13 + 104]
        inc r13
        add r15, 96
        add r12, 8
        jmp ijg_jdsample_LBB2_2
ijg_jdsample_LBB2_4:
        and dword[rbx + 184], 0
        mov eax, dword[r14 + 420]
        xor edx, edx
        mov r15, qword[rbp - 64]
        mov r12d, dword[rbp + 16]
        mov r8, qword[rbp - 56]
ijg_jdsample_LBB2_5:
        sub eax, edx
        mov ecx, dword[rbx + 188]
        cmp eax, ecx
        cmovae eax, ecx
        mov ecx, dword[r15]
        sub r12d, ecx
        cmp eax, r12d
        cmovb r12d, eax
        mov rax, qword[r14 + 648]
        lea rsi, [rbx + 24]
        lea rcx, [r8 + 8*rcx]
        mov rdi, r14
        mov r8d, r12d
        call qword[rax + 8]
        add dword[r15], r12d
        sub dword[rbx + 188], r12d
        add r12d, dword[rbx + 184]
        mov dword[rbx + 184], r12d
        cmp r12d, dword[r14 + 420]
        jl ijg_jdsample_LBB2_7
        mov rax, qword[rbp - 48]
        inc dword[rax]
ijg_jdsample_LBB2_7:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdsample_noop_upsample:
        push rbp
        mov rbp, rsp
        and qword[rcx], 0
        pop rbp
        ret
ijg_jdsample_fullsize_upsample:
        push rbp
        mov rbp, rsp
        mov qword[rcx], rdx
        pop rbp
        ret
ijg_jdsample_h2v1_upsample:
        push rbp
        mov rbp, rsp
        mov rax, qword[rcx]
        xor ecx, ecx
ijg_jdsample_LBB5_1:
        movsxd rsi, dword[rdi + 420]
        cmp rcx, rsi
        jge ijg_jdsample_LBB5_6
        mov rsi, qword[rdx + 8*rcx]
        mov r8, qword[rax + 8*rcx]
        mov r9d, dword[rdi + 136]
        add r9, r8
ijg_jdsample_LBB5_3:
        cmp r8, r9
        jae ijg_jdsample_LBB5_5
        mov r10b, byte[rsi]
        inc rsi
        mov byte[r8], r10b
        mov byte[r8 + 1], r10b
        add r8, 2
        jmp ijg_jdsample_LBB5_3
ijg_jdsample_LBB5_5:
        inc rcx
        jmp ijg_jdsample_LBB5_1
ijg_jdsample_LBB5_6:
        pop rbp
        ret
ijg_jdsample_h2v2_upsample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rdi
        mov r15, qword[rcx]
        xor r12d, r12d
        xor r13d, r13d
ijg_jdsample_LBB6_1:
        movsxd rax, dword[r14 + 420]
        cmp r12, rax
        jge ijg_jdsample_LBB6_6
        mov rax, qword[rbx + 8*r13]
        mov rcx, qword[r15 + 8*r12]
        mov edx, dword[r14 + 136]
        add rdx, rcx
ijg_jdsample_LBB6_3:
        cmp rcx, rdx
        jae ijg_jdsample_LBB6_5
        mov sil, byte[rax]
        inc rax
        mov byte[rcx], sil
        mov byte[rcx + 1], sil
        add rcx, 2
        jmp ijg_jdsample_LBB6_3
ijg_jdsample_LBB6_5:
        mov ecx, r12d
        or ecx, 1
        mov r9d, dword[r14 + 136]
        mov rdi, r15
        mov esi, r12d
        mov rdx, r15
        push 1
        pop r8
        call jcopy_sample_rows
        inc r13
        add r12, 2
        jmp ijg_jdsample_LBB6_1
ijg_jdsample_LBB6_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jdsample_int_upsample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r8, rdx
        mov r15, rdi
        mov rax, qword[rdi + 640]
        mov r14, qword[rcx]
        movsxd rcx, dword[rsi + 4]
        movzx r12d, byte[rax + rcx + 232]
        movzx r11d, byte[rax + rcx + 242]
        lea eax, [r11 - 1]
        mov dword[rbp - 44], eax
        xor r13d, r13d
        xor ebx, ebx
        mov qword[rbp - 56], rdx
ijg_jdsample_LBB7_1:
        movsxd rax, dword[r15 + 420]
        cmp r13, rax
        jge ijg_jdsample_LBB7_11
        mov rax, qword[r8 + 8*rbx]
        mov rcx, qword[r14 + 8*r13]
        mov edx, dword[r15 + 136]
        add rdx, rcx
ijg_jdsample_LBB7_4:
        cmp rcx, rdx
        jae ijg_jdsample_LBB7_8
        mov sil, byte[rax]
        mov r9d, r12d
ijg_jdsample_LBB7_6:
        test r9d, r9d
        jle ijg_jdsample_LBB7_3
        mov byte[rcx], sil
        inc rcx
        dec r9d
        jmp ijg_jdsample_LBB7_6
ijg_jdsample_LBB7_3:
        inc rax
        jmp ijg_jdsample_LBB7_4
ijg_jdsample_LBB7_8:
        cmp r11b, 2
        jb ijg_jdsample_LBB7_10
        lea ecx, [r13 + 1]
        mov r9d, dword[r15 + 136]
        mov rdi, r14
        mov esi, r13d
        mov rdx, r14
        mov r8d, dword[rbp - 44]
        mov qword[rbp - 64], rbx
        mov rbx, r11
        call jcopy_sample_rows
        mov r11, rbx
        mov rbx, qword[rbp - 64]
        mov r8, qword[rbp - 56]
ijg_jdsample_LBB7_10:
        inc rbx
        add r13, r11
        jmp ijg_jdsample_LBB7_1
ijg_jdsample_LBB7_11:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
jpeg_idct_islow:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
        mov dword[rbp - 48], r8d
        mov qword[rbp - 72], rcx
        mov rax, qword[rdi + 440]
        mov qword[rbp - 64], rax
        mov rsi, qword[rsi + 88]
        xor edi, edi
        mov qword[rbp - 56], rdx
ijg_jidctint_LBB0_1:
        cmp edi, 16
        je ijg_jidctint_LBB0_20
        movsx r14, word[rdx + rdi + 16]
        test r14, r14
        jne ijg_jidctint_LBB0_9
        cmp word[rdx + rdi + 32], 0
        jne ijg_jidctint_LBB0_9
        cmp word[rdx + rdi + 48], 0
        jne ijg_jidctint_LBB0_9
        cmp word[rdx + rdi + 64], 0
        jne ijg_jidctint_LBB0_9
        cmp word[rdx + rdi + 80], 0
        jne ijg_jidctint_LBB0_9
        cmp word[rdx + rdi + 96], 0
        jne ijg_jidctint_LBB0_9
        cmp word[rdx + rdi + 112], 0
        je ijg_jidctint_LBB0_15
ijg_jidctint_LBB0_9:
        movsx r8, word[rdx + rdi]
        movsxd rcx, dword[rsi + 2*rdi]
        imul rcx, r8
        test edi, edi
        jne ijg_jidctint_LBB0_12
        mov rbx, -1024
        cmp ecx, -1024
        jl ijg_jidctint_LBB0_13
        mov eax, 1023
        cmp rcx, rax
        cmovge rcx, rax
ijg_jidctint_LBB0_12:
        mov rbx, rcx
ijg_jidctint_LBB0_13:
        movsx rcx, word[rdx + rdi + 64]
        movsxd r8, dword[rsi + 2*rdi + 128]
        imul r8, rcx
        shl rbx, 13
        shl r8, 13
        lea r11, [r8 + rbx]
        add r11, 1024
        or rbx, 1024
        sub rbx, r8
        movsx rcx, word[rdx + rdi + 32]
        movsxd r8, dword[rsi + 2*rdi + 64]
        imul r8, rcx
        movsx rcx, word[rdx + rdi + 96]
        movsxd r9, dword[rsi + 2*rdi + 192]
        imul r9, rcx
        lea rcx, [r9 + r8]
        imul rcx, rcx, 4433
        imul r8, r8, 6270
        add r8, rcx
        imul r9, r9, -15137
        add r9, rcx
        lea r12, [r8 + r11]
        sub r11, r8
        lea r15, [r9 + rbx]
        sub rbx, r9
        movsx rcx, word[rdx + rdi + 112]
        movsxd r8, dword[rsi + 2*rdi + 224]
        imul r8, rcx
        movsx r9, word[rdx + rdi + 80]
        movsxd rcx, dword[rsi + 2*rdi + 160]
        imul rcx, r9
        movsx r10, word[rdx + rdi + 48]
        movsxd r9, dword[rsi + 2*rdi + 96]
        imul r9, r10
        movsxd r13, dword[rsi + 2*rdi + 32]
        imul r13, r14
        lea r10, [r9 + r8]
        lea r14, [rcx + r13]
        lea rax, [r14 + r10]
        imul rax, rax, 9633
        imul r10, r10, -16069
        mov rdx, rsi
        imul rsi, r14, -3196
        add r10, rax
        add rsi, rax
        lea rax, [r8 + r13]
        imul rax, rax, -7373
        imul r14, r8, 2446
        imul r8, r13, 12299
        add r14, rax
        add r8, rax
        add r8, rsi
        lea rax, [r9 + rcx]
        imul rax, rax, -20995
        imul r13, rcx, 16819
        add r13, rax
        add r13, rsi
        mov rsi, rdx
        mov rdx, qword[rbp - 56]
        imul rcx, r9, 25172
        add rcx, rax
        add r14, r10
        add rcx, r10
        lea rax, [r8 + r12]
        shr rax, 11
        mov dword[rbp + 2*rdi - 336], eax
        sub r12, r8
        shr r12, 11
        mov dword[rbp + 2*rdi - 112], r12d
        lea rax, [rcx + r15]
        shr rax, 11
        mov dword[rbp + 2*rdi - 304], eax
        sub r15, rcx
        shr r15, 11
        mov dword[rbp + 2*rdi - 144], r15d
        lea rax, [rbx + r13]
        shr rax, 11
        mov dword[rbp + 2*rdi - 272], eax
        sub rbx, r13
        shr rbx, 11
        mov dword[rbp + 2*rdi - 176], ebx
        lea rax, [r14 + r11]
        shr rax, 11
        mov dword[rbp + 2*rdi - 240], eax
        sub r11, r14
        shr r11, 11
        mov ecx, 128
ijg_jidctint_LBB0_14:
        lea rax, [rcx + rbp]
        add rax, -336
        mov dword[rax + 2*rdi], r11d
        add rdi, 2
        jmp ijg_jidctint_LBB0_1
ijg_jidctint_LBB0_15:
        movsx ecx, word[rdx + rdi]
        imul ecx, dword[rsi + 2*rdi]
        test edi, edi
        jne ijg_jidctint_LBB0_18
        mov r11d, -1024
        cmp ecx, -1024
        jl ijg_jidctint_LBB0_19
        mov eax, 1023
        cmp ecx, eax
        cmovge ecx, eax
ijg_jidctint_LBB0_18:
        mov r11d, ecx
ijg_jidctint_LBB0_19:
        shl r11d, 2
        mov dword[rbp + 2*rdi - 336], r11d
        mov dword[rbp + 2*rdi - 304], r11d
        mov dword[rbp + 2*rdi - 272], r11d
        mov dword[rbp + 2*rdi - 240], r11d
        mov dword[rbp + 2*rdi - 208], r11d
        mov dword[rbp + 2*rdi - 176], r11d
        mov dword[rbp + 2*rdi - 144], r11d
        mov ecx, 224
        jmp ijg_jidctint_LBB0_14
ijg_jidctint_LBB0_20:
        mov eax, dword[rbp - 48]
        mov qword[rbp - 48], rax
        push 7
        pop r9
ijg_jidctint_LBB0_21:
        cmp r9, 71
        je ijg_jidctint_LBB0_32
        mov rax, qword[rbp - 72]
        mov rsi, qword[rax + r9 - 7]
        add rsi, qword[rbp - 48]
        movsxd r11, dword[rbp + 4*r9 - 364]
        add r11, 16400
        mov r13d, dword[rbp + 4*r9 - 360]
        mov r14d, dword[rbp + 4*r9 - 356]
        mov eax, r14d
        or eax, r13d
        jne ijg_jidctint_LBB0_28
        xor r14d, r14d
        cmp dword[rbp + 4*r9 - 352], 0
        jne ijg_jidctint_LBB0_28
        cmp dword[rbp + 4*r9 - 348], 0
        jne ijg_jidctint_LBB0_28
        cmp dword[rbp + 4*r9 - 344], 0
        jne ijg_jidctint_LBB0_28
        cmp dword[rbp + 4*r9 - 340], 0
        jne ijg_jidctint_LBB0_28
        cmp dword[rbp + 4*r9 - 336], 0
        je ijg_jidctint_LBB0_31
ijg_jidctint_LBB0_28:
        mov qword[rbp - 56], rsi
        mov esi, dword[rbp + 4*r9 - 352]
        mov eax, dword[rbp + 4*r9 - 348]
        lea ebx, [r11 + rax]
        shl ebx, 13
        sub r11d, eax
        shl r11d, 13
        mov eax, dword[rbp + 4*r9 - 340]
        lea ecx, [rax + r14]
        imul ecx, ecx, 4433
        imul edx, r14d, 6270
        add edx, ecx
        imul eax, eax, -15137
        add eax, ecx
        lea r12d, [rdx + rbx]
        sub ebx, edx
        lea r14d, [rax + r11]
        sub r11d, eax
        mov eax, dword[rbp + 4*r9 - 336]
        mov r8d, dword[rbp + 4*r9 - 344]
        lea ecx, [rsi + rax]
        lea edx, [r8 + r13]
        lea edi, [rcx + rdx]
        imul r15d, edi, 9633
        imul edi, ecx, -16069
        imul ecx, edx, -3196
        add edi, r15d
        add ecx, r15d
        lea edx, [rax + r13]
        imul r10d, edx, -7373
        imul r15d, eax, 2446
        imul edx, r13d, 12299
        add r15d, r10d
        add edx, r10d
        add edx, ecx
        lea eax, [rsi + r8]
        imul eax, eax, -20995
        imul r13d, r8d, 16819
        add r13d, eax
        add r13d, ecx
        imul ecx, esi, 25172
        add ecx, eax
        add r15d, edi
        add ecx, edi
        lea esi, [rdx + r12]
        sub r12d, edx
        lea r8d, [rcx + r14]
        sub r14d, ecx
        lea eax, [r11 + r13]
        sub r11d, r13d
        shr esi, 18
        mov edi, 1023
        and esi, edi
        mov rdx, qword[rbp - 64]
        mov cl, byte[rdx + rsi - 384]
        mov rsi, qword[rbp - 56]
        mov byte[rsi], cl
        shr r12d, 18
        and r12d, edi
        mov cl, byte[rdx + r12 - 384]
        mov byte[rsi + 7], cl
        shr r8d, 18
        and r8d, edi
        mov cl, byte[rdx + r8 - 384]
        mov byte[rsi + 1], cl
        shr r14d, 18
        and r14d, edi
        mov cl, byte[rdx + r14 - 384]
        mov byte[rsi + 6], cl
        shr eax, 18
        and eax, edi
        mov al, byte[rdx + rax - 384]
        mov byte[rsi + 2], al
        shr r11d, 18
        and r11d, edi
        mov al, byte[rdx + r11 - 384]
        mov byte[rsi + 5], al
        lea eax, [r15 + rbx]
        shr eax, 18
        and eax, edi
        mov al, byte[rdx + rax - 384]
        mov byte[rsi + 3], al
        sub ebx, r15d
        shr ebx, 18
        and ebx, edi
        mov cl, byte[rdx + rbx - 384]
        push 4
ijg_jidctint_LBB0_29:
        pop rdx
        mov byte[rsi + rdx], cl
        add r9, 8
        jmp ijg_jidctint_LBB0_21
ijg_jidctint_LBB0_31:
        shr r11d, 5
        and r11d, 1023
        mov rax, qword[rbp - 64]
        movzx ecx, byte[rax + r11 - 384]
        movd xmm0, ecx
        punpcklbw xmm0, xmm0
        pshuflw xmm0, xmm0, 0
        movd dword[rsi], xmm0
        mov byte[rsi + 4], cl
        mov byte[rsi + 5], cl
        mov byte[rsi + 6], cl
        push 7
        jmp ijg_jidctint_LBB0_29
ijg_jidctint_LBB0_32:
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
jinit_memory_mgr:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        and qword[rdi + 8], 0
        call jpeg_mem_init
        mov r15, rax
        mov esi, 168
        mov rdi, rbx
        call jpeg_get_small
        mov r14, rax
        test rax, rax
        jne ijg_jmemmgr_LBB0_2
        mov rdi, rbx
        call jpeg_mem_term
        mov rax, qword[rbx]
        mov qword[rax + 40], 56
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jmemmgr_LBB0_2:
        lea rax, [ijg_jmemmgr_alloc_small]
        mov qword[r14], rax
        lea rax, [ijg_jmemmgr_alloc_large]
        mov qword[r14 + 8], rax
        lea rax, [ijg_jmemmgr_alloc_sarray]
        mov qword[r14 + 16], rax
        lea rax, [ijg_jmemmgr_alloc_barray]
        mov qword[r14 + 24], rax
        lea rax, [ijg_jmemmgr_request_virt_sarray]
        mov qword[r14 + 32], rax
        lea rax, [ijg_jmemmgr_request_virt_barray]
        mov qword[r14 + 40], rax
        lea rax, [ijg_jmemmgr_realize_virt_arrays]
        mov qword[r14 + 48], rax
        lea rax, [ijg_jmemmgr_access_virt_sarray]
        mov qword[r14 + 56], rax
        lea rax, [ijg_jmemmgr_access_virt_barray]
        mov qword[r14 + 64], rax
        lea rax, [ijg_jmemmgr_free_pool]
        mov qword[r14 + 72], rax
        lea rax, [ijg_jmemmgr_self_destruct]
        mov qword[r14 + 80], rax
        mov qword[r14 + 96], 1000000000
        mov qword[r14 + 88], r15
        push 1
        pop rax
ijg_jmemmgr_LBB0_3:
        test eax, eax
        js ijg_jmemmgr_LBB0_5
        mov ecx, eax
        and qword[r14 + 8*rcx + 104], 0
        and qword[r14 + 8*rcx + 120], 0
        dec eax
        jmp ijg_jmemmgr_LBB0_3
ijg_jmemmgr_LBB0_5:
        xorps xmm0, xmm0
        movups dqword[r14 + 136], xmm0
        mov qword[r14 + 152], 168
        mov qword[rbx + 8], r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_alloc_small:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13, rdx
        mov r15d, esi
        mov r14, rdi
        mov rbx, qword[rdi + 8]
        cmp rdx, 999999977
        jb ijg_jmemmgr_LBB1_2
        mov rax, qword[r14]
        mov rcx, 4294967352
        mov qword[rax + 40], rcx
        mov rax, qword[r14]
        mov rdi, r14
        call qword[rax]
ijg_jmemmgr_LBB1_2:
        add r13, 7
        cmp r15d, 2
        jb ijg_jmemmgr_LBB1_4
        mov rax, qword[r14]
        mov dword[rax + 40], 15
        mov dword[rax + 44], r15d
        mov rax, qword[r14]
        mov rdi, r14
        call qword[rax]
ijg_jmemmgr_LBB1_4:
        and r13, -8
        movsxd rcx, r15d
        lea rdx, [rbx + 8*rcx]
        add rdx, 104
        xor r12d, r12d
        mov rax, rdx
ijg_jmemmgr_LBB1_5:
        mov rax, qword[rax]
        test rax, rax
        je ijg_jmemmgr_LBB1_7
        mov r12, rax
        cmp qword[rax + 16], r13
        jb ijg_jmemmgr_LBB1_5
        jmp ijg_jmemmgr_LBB1_14
ijg_jmemmgr_LBB1_7:
        mov qword[rbp - 48], rdx
        mov qword[rbp - 56], rbx
        test r12, r12
        lea rax, [ijg_jmemmgr_first_pool_slop]
        lea rdx, [ijg_jmemmgr_extra_pool_slop]
        cmove rdx, rax
        mov rsi, r13
        add r13, 24
        mov rax, qword[rdx + 8*rcx]
        mov ebx, 999999976
        mov qword[rbp - 64], rsi
        sub rbx, rsi
        cmp rax, rbx
        cmovb rbx, rax
ijg_jmemmgr_LBB1_8:
        lea r15, [rbx + r13]
        mov rdi, r14
        mov rsi, r15
        call jpeg_get_small
        test rax, rax
        jne ijg_jmemmgr_LBB1_11
        mov r15, rbx
        shr r15, 1
        cmp rbx, 99
        mov rbx, r15
        ja ijg_jmemmgr_LBB1_8
        mov rax, qword[r14]
        mov rcx, 8589934648
        mov qword[rax + 40], rcx
        mov rax, qword[r14]
        mov rdi, r14
        call qword[rax]
        mov rbx, r15
        jmp ijg_jmemmgr_LBB1_8
ijg_jmemmgr_LBB1_11:
        mov rcx, qword[rbp - 56]
        add qword[rcx + 152], r15
        mov r13, qword[rbp - 64]
        add rbx, r13
        xorps xmm0, xmm0
        movups dqword[rax], xmm0
        mov qword[rax + 16], rbx
        test r12, r12
        je ijg_jmemmgr_LBB1_12
        mov qword[r12], rax
        jmp ijg_jmemmgr_LBB1_14
ijg_jmemmgr_LBB1_12:
        mov rcx, qword[rbp - 48]
        mov qword[rcx], rax
ijg_jmemmgr_LBB1_14:
        mov rdx, qword[rax + 8]
        lea rcx, [rax + rdx]
        add rcx, 24
        add rdx, r13
        mov qword[rax + 8], rdx
        sub qword[rax + 16], r13
        mov rax, rcx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_alloc_large:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r12d, esi
        mov r15, rdi
        mov r14, qword[rdi + 8]
        cmp rdx, 999999977
        jb ijg_jmemmgr_LBB2_2
        mov rax, qword[r15]
        mov rcx, 12884901944
        mov qword[rax + 40], rcx
        mov rax, qword[r15]
        mov rdi, r15
        call qword[rax]
ijg_jmemmgr_LBB2_2:
        add rbx, 7
        and rbx, -8
        cmp r12d, 2
        jb ijg_jmemmgr_LBB2_4
        mov rax, qword[r15]
        mov dword[rax + 40], 15
        mov dword[rax + 44], r12d
        mov rax, qword[r15]
        mov rdi, r15
        call qword[rax]
ijg_jmemmgr_LBB2_4:
        mov dword[rbp - 44], r12d
        lea r13, [rbx + 24]
        mov rdi, r15
        mov rsi, r13
        call jpeg_get_large
        mov r12, rax
        test rax, rax
        jne ijg_jmemmgr_LBB2_6
        mov rax, qword[r15]
        mov rcx, 17179869240
        mov qword[rax + 40], rcx
        mov rax, qword[r15]
        mov rdi, r15
        call qword[rax]
ijg_jmemmgr_LBB2_6:
        add qword[r14 + 152], r13
        movsxd rax, dword[rbp - 44]
        mov rcx, qword[r14 + 8*rax + 120]
        mov qword[r12], rcx
        mov qword[r12 + 8], rbx
        and qword[r12 + 16], 0
        mov qword[r14 + 8*rax + 120], r12
        add r12, 24
        mov rax, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_alloc_sarray:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 48], ecx
        mov ecx, edx
        mov dword[rbp - 44], esi
        mov r12, rdi
        mov rbx, qword[rdi + 8]
        mov r14d, edx
        xor r15d, r15d
        mov eax, 999999976
        xor edx, edx
        div ecx
        mov r13d, eax
        cmp ecx, 999999977
        jb ijg_jmemmgr_LBB3_2
        mov rax, qword[r12]
        mov dword[rax + 40], 72
        mov rdi, r12
        call qword[rax]
ijg_jmemmgr_LBB3_2:
        mov eax, dword[rbp - 48]
        mov edx, eax
        cmp r13d, eax
        cmovae r13d, eax
        mov dword[rbx + 160], r13d
        shl rdx, 3
        mov qword[rbp - 56], r12
        mov rdi, r12
        mov esi, dword[rbp - 44]
        call ijg_jmemmgr_alloc_small
        mov r12, rax
ijg_jmemmgr_LBB3_3:
        mov eax, dword[rbp - 48]
        mov ebx, eax
        sub ebx, r15d
        jbe ijg_jmemmgr_LBB3_8
        cmp r13d, ebx
        cmovb ebx, r13d
        mov rdx, rbx
        imul rdx, r14
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 44]
        call ijg_jmemmgr_alloc_large
        mov ecx, ebx
ijg_jmemmgr_LBB3_5:
        sub ecx, 1
        jb ijg_jmemmgr_LBB3_6
        mov edx, r15d
        inc r15d
        mov qword[r12 + 8*rdx], rax
        add rax, r14
        jmp ijg_jmemmgr_LBB3_5
ijg_jmemmgr_LBB3_6:
        mov r13d, ebx
        jmp ijg_jmemmgr_LBB3_3
ijg_jmemmgr_LBB3_8:
        mov rax, r12
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_alloc_barray:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 48], ecx
        mov ecx, edx
        mov dword[rbp - 44], esi
        mov r13, rdi
        mov r12, qword[rdi + 8]
        mov r14d, edx
        shl r14, 7
        xor ebx, ebx
        mov eax, 999999976
        xor edx, edx
        div r14
        mov r15, rax
        cmp ecx, 7812500
        jb ijg_jmemmgr_LBB4_2
        mov rax, qword[r13]
        mov dword[rax + 40], 72
        mov rdi, r13
        call qword[rax]
ijg_jmemmgr_LBB4_2:
        mov edx, dword[rbp - 48]
        cmp r15, rdx
        cmovae r15, rdx
        mov dword[r12 + 160], r15d
        shl rdx, 3
        mov qword[rbp - 56], r13
        mov rdi, r13
        mov esi, dword[rbp - 44]
        call ijg_jmemmgr_alloc_small
        mov r12, rax
ijg_jmemmgr_LBB4_3:
        mov eax, dword[rbp - 48]
        mov r13d, eax
        sub r13d, ebx
        jbe ijg_jmemmgr_LBB4_8
        cmp r15d, r13d
        cmovb r13d, r15d
        mov rdx, r14
        imul rdx, r13
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 44]
        call ijg_jmemmgr_alloc_large
        mov ecx, r13d
ijg_jmemmgr_LBB4_5:
        sub ecx, 1
        jb ijg_jmemmgr_LBB4_6
        mov edx, ebx
        inc ebx
        mov qword[r12 + 8*rdx], rax
        add rax, r14
        jmp ijg_jmemmgr_LBB4_5
ijg_jmemmgr_LBB4_6:
        mov r15d, r13d
        jmp ijg_jmemmgr_LBB4_3
ijg_jmemmgr_LBB4_8:
        mov rax, r12
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_request_virt_sarray:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], r9d
        mov r12d, r8d
        mov r15d, ecx
        mov dword[rbp - 44], edx
        mov r13d, esi
        mov rbx, rdi
        mov r14, qword[rdi + 8]
        cmp esi, 1
        je ijg_jmemmgr_LBB5_2
        mov rax, qword[rbx]
        mov dword[rax + 40], 15
        mov dword[rax + 44], r13d
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jmemmgr_LBB5_2:
        mov edx, 152
        mov rdi, rbx
        mov esi, r13d
        call ijg_jmemmgr_alloc_small
        and qword[rax], 0
        mov dword[rax + 8], r12d
        mov dword[rax + 12], r15d
        mov ecx, dword[rbp - 48]
        mov dword[rax + 16], ecx
        mov ecx, dword[rbp - 44]
        mov dword[rax + 36], ecx
        and dword[rax + 44], 0
        mov rcx, qword[r14 + 136]
        mov qword[rax + 48], rcx
        mov qword[r14 + 136], rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_request_virt_barray:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], r9d
        mov r12d, r8d
        mov r15d, ecx
        mov dword[rbp - 44], edx
        mov r13d, esi
        mov rbx, rdi
        mov r14, qword[rdi + 8]
        cmp esi, 1
        je ijg_jmemmgr_LBB6_2
        mov rax, qword[rbx]
        mov dword[rax + 40], 15
        mov dword[rax + 44], r13d
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
ijg_jmemmgr_LBB6_2:
        mov edx, 152
        mov rdi, rbx
        mov esi, r13d
        call ijg_jmemmgr_alloc_small
        and qword[rax], 0
        mov dword[rax + 8], r12d
        mov dword[rax + 12], r15d
        mov ecx, dword[rbp - 48]
        mov dword[rax + 16], ecx
        mov ecx, dword[rbp - 44]
        mov dword[rax + 36], ecx
        and dword[rax + 44], 0
        mov rcx, qword[r14 + 144]
        mov qword[rax + 48], rcx
        mov qword[r14 + 144], rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_realize_virt_arrays:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 48], rdi
        mov rax, qword[rdi + 8]
        mov qword[rbp - 56], rax
        lea r12, [rax + 136]
        xor r14d, r14d
        xor r15d, r15d
        mov rax, r12
ijg_jmemmgr_LBB7_1:
        mov rax, qword[rax]
        test rax, rax
        je ijg_jmemmgr_LBB7_5
        cmp qword[rax], 0
        jne ijg_jmemmgr_LBB7_4
        mov ecx, dword[rax + 8]
        mov edx, dword[rax + 12]
        mov esi, dword[rax + 16]
        imul rsi, rdx
        add r14, rsi
        imul rcx, rdx
        add r15, rcx
ijg_jmemmgr_LBB7_4:
        add rax, 48
        jmp ijg_jmemmgr_LBB7_1
ijg_jmemmgr_LBB7_5:
        mov rax, qword[rbp - 56]
        lea r13, [rax + 144]
        mov rax, r13
ijg_jmemmgr_LBB7_6:
        mov rax, qword[rax]
        test rax, rax
        je ijg_jmemmgr_LBB7_10
        cmp qword[rax], 0
        jne ijg_jmemmgr_LBB7_9
        mov ecx, dword[rax + 8]
        mov edx, dword[rax + 12]
        shl rdx, 7
        mov esi, dword[rax + 16]
        imul rsi, rdx
        add r14, rsi
        imul rcx, rdx
        add r15, rcx
ijg_jmemmgr_LBB7_9:
        add rax, 48
        jmp ijg_jmemmgr_LBB7_6
ijg_jmemmgr_LBB7_10:
        test r14, r14
        jle ijg_jmemmgr_LBB7_29
        mov rax, qword[rbp - 56]
        mov rcx, qword[rax + 152]
        mov rdi, qword[rbp - 48]
        mov rsi, r14
        mov rdx, r15
        call jpeg_mem_available
        mov ebx, 1000000000
        cmp rax, r15
        jge ijg_jmemmgr_LBB7_13
        cqo
        idiv r14
        cmp rax, 2
        push 1
        pop rbx
        cmovge rbx, rax
ijg_jmemmgr_LBB7_13:
        push 1
        pop r14
        mov r15, qword[rbp - 48]
ijg_jmemmgr_LBB7_14:
        mov r12, qword[r12]
        test r12, r12
        je ijg_jmemmgr_LBB7_15
        cmp qword[r12], 0
        jne ijg_jmemmgr_LBB7_25
        mov ecx, dword[r12 + 8]
        mov esi, dword[r12 + 16]
        lea rax, [rcx - 1]
        cqo
        idiv rsi
        cmp rax, rbx
        jge ijg_jmemmgr_LBB7_23
        mov dword[r12 + 20], ecx
        jmp ijg_jmemmgr_LBB7_24
ijg_jmemmgr_LBB7_23:
        imul esi, ebx
        mov dword[r12 + 20], esi
        lea rsi, [r12 + 56]
        mov edx, dword[r12 + 12]
        imul rdx, rcx
        mov rdi, r15
        call jpeg_open_backing_store
        mov dword[r12 + 44], 1
        mov ecx, dword[r12 + 20]
ijg_jmemmgr_LBB7_24:
        mov edx, dword[r12 + 12]
        mov rdi, r15
        mov esi, r14d
        call ijg_jmemmgr_alloc_sarray
        mov qword[r12], rax
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 160]
        mov dword[r12 + 24], eax
        and qword[r12 + 28], 0
        and dword[r12 + 40], 0
ijg_jmemmgr_LBB7_25:
        add r12, 48
        jmp ijg_jmemmgr_LBB7_14
ijg_jmemmgr_LBB7_15:
        push 1
        pop r14
ijg_jmemmgr_LBB7_16:
        mov r13, qword[r13]
        test r13, r13
        je ijg_jmemmgr_LBB7_29
        cmp qword[r13], 0
        jne ijg_jmemmgr_LBB7_28
        mov ecx, dword[r13 + 8]
        mov esi, dword[r13 + 16]
        lea rax, [rcx - 1]
        cqo
        idiv rsi
        cmp rax, rbx
        jge ijg_jmemmgr_LBB7_26
        mov dword[r13 + 20], ecx
        mov r15, qword[rbp - 48]
        jmp ijg_jmemmgr_LBB7_27
ijg_jmemmgr_LBB7_26:
        imul esi, ebx
        mov dword[r13 + 20], esi
        lea rsi, [r13 + 56]
        mov edx, dword[r13 + 12]
        imul rdx, rcx
        shl rdx, 7
        mov r15, qword[rbp - 48]
        mov rdi, r15
        call jpeg_open_backing_store
        mov dword[r13 + 44], 1
        mov ecx, dword[r13 + 20]
ijg_jmemmgr_LBB7_27:
        mov edx, dword[r13 + 12]
        mov rdi, r15
        mov esi, r14d
        call ijg_jmemmgr_alloc_barray
        mov qword[r13], rax
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 160]
        mov dword[r13 + 24], eax
        and qword[r13 + 28], 0
        and dword[r13 + 40], 0
ijg_jmemmgr_LBB7_28:
        add r13, 48
        jmp ijg_jmemmgr_LBB7_16
ijg_jmemmgr_LBB7_29:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_access_virt_sarray:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], r8d
        mov r15d, edx
        mov r14, rsi
        mov r12, rdi
        lea r13d, [rcx + r15]
        cmp r13d, dword[rsi + 8]
        ja ijg_jmemmgr_LBB8_3
        cmp ecx, dword[r14 + 16]
        ja ijg_jmemmgr_LBB8_3
        cmp qword[r14], 0
        jne ijg_jmemmgr_LBB8_4
ijg_jmemmgr_LBB8_3:
        mov rax, qword[r12]
        mov dword[rax + 40], 23
        mov rdi, r12
        call qword[rax]
ijg_jmemmgr_LBB8_4:
        mov eax, dword[r14 + 28]
        cmp r15d, eax
        jb ijg_jmemmgr_LBB8_6
        add eax, dword[r14 + 20]
        cmp r13d, eax
        jbe ijg_jmemmgr_LBB8_13
ijg_jmemmgr_LBB8_6:
        cmp dword[r14 + 44], 0
        jne ijg_jmemmgr_LBB8_8
        mov rax, qword[r12]
        mov dword[rax + 40], 71
        mov rdi, r12
        call qword[rax]
ijg_jmemmgr_LBB8_8:
        cmp dword[r14 + 40], 0
        je ijg_jmemmgr_LBB8_10
        push 1
        pop rdx
        mov rdi, r12
        mov rsi, r14
        call ijg_jmemmgr_do_sarray_io
        and dword[r14 + 40], 0
ijg_jmemmgr_LBB8_10:
        mov eax, r15d
        cmp r15d, dword[r14 + 28]
        ja ijg_jmemmgr_LBB8_12
        mov ecx, r13d
        mov eax, dword[r14 + 20]
        sub rcx, rax
        xor eax, eax
        test rcx, rcx
        cmovg rax, rcx
ijg_jmemmgr_LBB8_12:
        mov dword[r14 + 28], eax
        mov rdi, r12
        mov rsi, r14
        xor edx, edx
        call ijg_jmemmgr_do_sarray_io
ijg_jmemmgr_LBB8_13:
        mov ebx, dword[r14 + 32]
        cmp ebx, r13d
        jae ijg_jmemmgr_LBB8_25
        cmp ebx, r15d
        jae ijg_jmemmgr_LBB8_18
        cmp dword[rbp - 44], 0
        je ijg_jmemmgr_LBB8_21
        mov rax, qword[r12]
        mov dword[rax + 40], 23
        mov rdi, r12
        call qword[rax]
        mov ebx, r15d
        jmp ijg_jmemmgr_LBB8_17
ijg_jmemmgr_LBB8_18:
        cmp dword[rbp - 44], 0
        je ijg_jmemmgr_LBB8_19
ijg_jmemmgr_LBB8_17:
        mov dword[r14 + 32], r13d
        cmp dword[r14 + 36], 0
        jne ijg_jmemmgr_LBB8_22
        jmp ijg_jmemmgr_LBB8_26
ijg_jmemmgr_LBB8_21:
        cmp dword[r14 + 36], 0
        mov ebx, r15d
        je ijg_jmemmgr_LBB8_20
ijg_jmemmgr_LBB8_22:
        mov r12d, dword[r14 + 12]
        mov eax, dword[r14 + 28]
        sub ebx, eax
        sub r13d, eax
ijg_jmemmgr_LBB8_23:
        cmp rbx, r13
        jae ijg_jmemmgr_LBB8_25
        mov rax, qword[r14]
        mov rdi, qword[rax + 8*rbx]
        xor esi, esi
        mov rdx, r12
        call memset
        inc rbx
        jmp ijg_jmemmgr_LBB8_23
ijg_jmemmgr_LBB8_25:
        cmp dword[rbp - 44], 0
        je ijg_jmemmgr_LBB8_27
ijg_jmemmgr_LBB8_26:
        mov dword[r14 + 40], 1
ijg_jmemmgr_LBB8_27:
        sub r15d, dword[r14 + 28]
        shl r15, 3
        add r15, qword[r14]
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_LBB8_19:
        cmp dword[r14 + 36], 0
        jne ijg_jmemmgr_LBB8_22
ijg_jmemmgr_LBB8_20:
        mov rax, qword[r12]
        mov dword[rax + 40], 23
        mov rdi, r12
        call qword[rax]
        jmp ijg_jmemmgr_LBB8_27
ijg_jmemmgr_access_virt_barray:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], r8d
        mov r15d, edx
        mov r14, rsi
        mov r12, rdi
        lea r13d, [rcx + r15]
        cmp r13d, dword[rsi + 8]
        ja ijg_jmemmgr_LBB9_3
        cmp ecx, dword[r14 + 16]
        ja ijg_jmemmgr_LBB9_3
        cmp qword[r14], 0
        jne ijg_jmemmgr_LBB9_4
ijg_jmemmgr_LBB9_3:
        mov rax, qword[r12]
        mov dword[rax + 40], 23
        mov rdi, r12
        call qword[rax]
ijg_jmemmgr_LBB9_4:
        mov eax, dword[r14 + 28]
        cmp r15d, eax
        jb ijg_jmemmgr_LBB9_6
        add eax, dword[r14 + 20]
        cmp r13d, eax
        jbe ijg_jmemmgr_LBB9_13
ijg_jmemmgr_LBB9_6:
        cmp dword[r14 + 44], 0
        jne ijg_jmemmgr_LBB9_8
        mov rax, qword[r12]
        mov dword[rax + 40], 71
        mov rdi, r12
        call qword[rax]
ijg_jmemmgr_LBB9_8:
        cmp dword[r14 + 40], 0
        je ijg_jmemmgr_LBB9_10
        push 1
        pop rdx
        mov rdi, r12
        mov rsi, r14
        call ijg_jmemmgr_do_barray_io
        and dword[r14 + 40], 0
ijg_jmemmgr_LBB9_10:
        mov eax, r15d
        cmp r15d, dword[r14 + 28]
        ja ijg_jmemmgr_LBB9_12
        mov ecx, r13d
        mov eax, dword[r14 + 20]
        sub rcx, rax
        xor eax, eax
        test rcx, rcx
        cmovg rax, rcx
ijg_jmemmgr_LBB9_12:
        mov dword[r14 + 28], eax
        mov rdi, r12
        mov rsi, r14
        xor edx, edx
        call ijg_jmemmgr_do_barray_io
ijg_jmemmgr_LBB9_13:
        mov ebx, dword[r14 + 32]
        cmp ebx, r13d
        jae ijg_jmemmgr_LBB9_25
        cmp ebx, r15d
        jae ijg_jmemmgr_LBB9_18
        cmp dword[rbp - 44], 0
        je ijg_jmemmgr_LBB9_21
        mov rax, qword[r12]
        mov dword[rax + 40], 23
        mov rdi, r12
        call qword[rax]
        mov ebx, r15d
        jmp ijg_jmemmgr_LBB9_17
ijg_jmemmgr_LBB9_18:
        cmp dword[rbp - 44], 0
        je ijg_jmemmgr_LBB9_19
ijg_jmemmgr_LBB9_17:
        mov dword[r14 + 32], r13d
        cmp dword[r14 + 36], 0
        jne ijg_jmemmgr_LBB9_22
        jmp ijg_jmemmgr_LBB9_26
ijg_jmemmgr_LBB9_21:
        cmp dword[r14 + 36], 0
        mov ebx, r15d
        je ijg_jmemmgr_LBB9_20
ijg_jmemmgr_LBB9_22:
        mov r12d, dword[r14 + 12]
        mov eax, dword[r14 + 28]
        shl r12, 7
        sub ebx, eax
        sub r13d, eax
ijg_jmemmgr_LBB9_23:
        cmp rbx, r13
        jae ijg_jmemmgr_LBB9_25
        mov rax, qword[r14]
        mov rdi, qword[rax + 8*rbx]
        xor esi, esi
        mov rdx, r12
        call memset
        inc rbx
        jmp ijg_jmemmgr_LBB9_23
ijg_jmemmgr_LBB9_25:
        cmp dword[rbp - 44], 0
        je ijg_jmemmgr_LBB9_27
ijg_jmemmgr_LBB9_26:
        mov dword[r14 + 40], 1
ijg_jmemmgr_LBB9_27:
        sub r15d, dword[r14 + 28]
        shl r15, 3
        add r15, qword[r14]
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_LBB9_19:
        cmp dword[r14 + 36], 0
        jne ijg_jmemmgr_LBB9_22
ijg_jmemmgr_LBB9_20:
        mov rax, qword[r12]
        mov dword[rax + 40], 23
        mov rdi, r12
        call qword[rax]
        jmp ijg_jmemmgr_LBB9_27
ijg_jmemmgr_free_pool:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        mov r15, qword[rdi + 8]
        cmp esi, 2
        jb ijg_jmemmgr_LBB10_2
        mov rax, qword[rbx]
        mov dword[rax + 40], 15
        mov dword[rax + 44], r14d
        mov rax, qword[rbx]
        mov rdi, rbx
        call qword[rax]
        jmp ijg_jmemmgr_LBB10_14
ijg_jmemmgr_LBB10_2:
        cmp r14d, 1
        jne ijg_jmemmgr_LBB10_14
        lea r12, [r15 + 136]
ijg_jmemmgr_LBB10_4:
        mov r12, qword[r12]
        test r12, r12
        je ijg_jmemmgr_LBB10_8
        cmp dword[r12 + 44], 0
        je ijg_jmemmgr_LBB10_7
        and dword[r12 + 44], 0
        lea rsi, [r12 + 56]
        mov rdi, rbx
        call qword[r12 + 72]
ijg_jmemmgr_LBB10_7:
        add r12, 48
        jmp ijg_jmemmgr_LBB10_4
ijg_jmemmgr_LBB10_8:
        and qword[r15 + 136], 0
        lea r12, [r15 + 144]
        mov r13, r12
ijg_jmemmgr_LBB10_9:
        mov r13, qword[r13]
        test r13, r13
        je ijg_jmemmgr_LBB10_13
        cmp dword[r13 + 44], 0
        je ijg_jmemmgr_LBB10_12
        and dword[r13 + 44], 0
        lea rsi, [r13 + 56]
        mov rdi, rbx
        call qword[r13 + 72]
ijg_jmemmgr_LBB10_12:
        add r13, 48
        jmp ijg_jmemmgr_LBB10_9
ijg_jmemmgr_LBB10_13:
        and qword[r12], 0
ijg_jmemmgr_LBB10_14:
        movsxd r12, r14d
        mov rsi, qword[r15 + 8*r12 + 120]
        and qword[r15 + 8*r12 + 120], 0
ijg_jmemmgr_LBB10_15:
        test rsi, rsi
        je ijg_jmemmgr_LBB10_17
        mov r13, qword[rsi]
        mov rax, qword[rsi + 8]
        mov rcx, qword[rsi + 16]
        lea r14, [rax + rcx]
        add r14, 24
        mov rdi, rbx
        mov rdx, r14
        call jpeg_free_large
        sub qword[r15 + 152], r14
        mov rsi, r13
        jmp ijg_jmemmgr_LBB10_15
ijg_jmemmgr_LBB10_17:
        mov rsi, qword[r15 + 8*r12 + 104]
        and qword[r15 + 8*r12 + 104], 0
ijg_jmemmgr_LBB10_18:
        test rsi, rsi
        je ijg_jmemmgr_LBB10_20
        mov r12, qword[rsi]
        mov rax, qword[rsi + 8]
        mov rcx, qword[rsi + 16]
        lea r14, [rax + rcx]
        add r14, 24
        mov rdi, rbx
        mov rdx, r14
        call jpeg_free_small
        sub qword[r15 + 152], r14
        mov rsi, r12
        jmp ijg_jmemmgr_LBB10_18
ijg_jmemmgr_LBB10_20:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_self_destruct:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        push 1
        pop r14
ijg_jmemmgr_LBB11_1:
        test r14d, r14d
        js ijg_jmemmgr_LBB11_3
        mov rdi, rbx
        mov esi, r14d
        call ijg_jmemmgr_free_pool
        dec r14d
        jmp ijg_jmemmgr_LBB11_1
ijg_jmemmgr_LBB11_3:
        mov rsi, qword[rbx + 8]
        mov edx, 168
        mov rdi, rbx
        call jpeg_free_small
        and qword[rbx + 8], 0
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp jpeg_mem_term
ijg_jmemmgr_do_sarray_io:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rsi
        mov qword[rbp - 64], rdi
        mov eax, dword[rsi + 12]
        mov r15d, dword[rsi + 28]
        mov qword[rbp - 56], rax
        imul r15, rax
        xor eax, eax
        test edx, edx
        setne al
        lea rcx, [rsi + 56]
        mov qword[rbp - 48], rcx
        lea r14, [8*rax + 56]
        xor r12d, r12d
ijg_jmemmgr_LBB12_1:
        mov eax, dword[rbx + 20]
        sub rax, r12
        jbe ijg_jmemmgr_LBB12_4
        mov r13d, dword[rbx + 8]
        mov ecx, dword[rbx + 24]
        cmp rax, rcx
        cmovb rcx, rax
        mov eax, dword[rbx + 28]
        add rax, r12
        mov edx, dword[rbx + 32]
        sub rdx, rax
        cmp rcx, rdx
        cmovl rdx, rcx
        sub r13, rax
        cmp rdx, r13
        cmovl r13, rdx
        test r13, r13
        jle ijg_jmemmgr_LBB12_4
        imul r13, qword[rbp - 56]
        mov rax, qword[rbx]
        mov rdx, qword[rax + 8*r12]
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 48]
        mov rcx, r15
        mov r8, r13
        call qword[rbx + r14]
        add r15, r13
        mov eax, dword[rbx + 24]
        add r12, rax
        jmp ijg_jmemmgr_LBB12_1
ijg_jmemmgr_LBB12_4:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_jmemmgr_do_barray_io:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rsi
        mov qword[rbp - 64], rdi
        mov r14d, dword[rsi + 12]
        mov r15d, dword[rsi + 28]
        shl r14, 7
        imul r15, r14
        xor eax, eax
        test edx, edx
        setne al
        lea rcx, [rsi + 56]
        mov qword[rbp - 56], rcx
        lea rax, [8*rax + 56]
        mov qword[rbp - 48], rax
        xor r12d, r12d
ijg_jmemmgr_LBB13_1:
        mov eax, dword[rbx + 20]
        sub rax, r12
        jbe ijg_jmemmgr_LBB13_4
        mov r13d, dword[rbx + 8]
        mov ecx, dword[rbx + 24]
        cmp rax, rcx
        cmovb rcx, rax
        mov eax, dword[rbx + 28]
        add rax, r12
        mov edx, dword[rbx + 32]
        sub rdx, rax
        cmp rcx, rdx
        cmovl rdx, rcx
        sub r13, rax
        cmp rdx, r13
        cmovl r13, rdx
        test r13, r13
        jle ijg_jmemmgr_LBB13_4
        imul r13, r14
        mov rax, qword[rbx]
        mov rdx, qword[rax + 8*r12]
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 56]
        mov rcx, r15
        mov r8, r13
        mov rax, qword[rbp - 48]
        call qword[rbx + rax]
        add r15, r13
        mov eax, dword[rbx + 24]
        add r12, rax
        jmp ijg_jmemmgr_LBB13_1
ijg_jmemmgr_LBB13_4:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
ijg_jmemmgr_first_pool_slop:
        dq 1600
        dq 16000
        align 16
ijg_jmemmgr_extra_pool_slop:
        dq 0
        dq 5000
; Generated native x86-64 assembly.
jdiv_round_up:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + rsi]
        dec rax
        cqo
        idiv rsi
        pop rbp
        ret
jround_up:
        push rbp
        mov rbp, rsp
        lea rcx, [rdi + rsi]
        dec rcx
        mov rax, rcx
        cqo
        idiv rsi
        sub rcx, rdx
        mov rax, rcx
        pop rbp
        ret
jcopy_sample_rows:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, r9d
        movsxd rax, esi
        lea r15, [rdi + 8*rax]
        movsxd rax, ecx
        lea r12, [rdx + 8*rax]
        xor r13d, r13d
ijg_jutils_LBB2_1:
        test ebx, ebx
        jle ijg_jutils_LBB2_3
        mov rsi, qword[r15 + r13]
        mov rdi, qword[r12 + r13]
        mov rdx, r14
        call memcpy
        dec ebx
        add r13, 8
        jmp ijg_jutils_LBB2_1
ijg_jutils_LBB2_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
jcopy_block_row:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov edx, edx
        shl rdx, 7
        mov rdi, rsi
        mov rsi, rax
        pop rbp
        jmp memcpy
        align 16
jpeg_natural_order:
        dd 0
        dd 1
        dd 8
        dd 16
        dd 9
        dd 2
        dd 3
        dd 10
        dd 17
        dd 24
        dd 32
        dd 25
        dd 18
        dd 11
        dd 4
        dd 5
        dd 12
        dd 19
        dd 26
        dd 33
        dd 40
        dd 48
        dd 41
        dd 34
        dd 27
        dd 20
        dd 13
        dd 6
        dd 7
        dd 14
        dd 21
        dd 28
        dd 35
        dd 42
        dd 49
        dd 56
        dd 57
        dd 50
        dd 43
        dd 36
        dd 29
        dd 22
        dd 15
        dd 23
        dd 30
        dd 37
        dd 44
        dd 51
        dd 58
        dd 59
        dd 52
        dd 45
        dd 38
        dd 31
        dd 39
        dd 46
        dd 53
        dd 60
        dd 61
        dd 54
        dd 47
        dd 55
        dd 62
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        align 16
jpeg_natural_order7:
        dd 0
        dd 1
        dd 8
        dd 16
        dd 9
        dd 2
        dd 3
        dd 10
        dd 17
        dd 24
        dd 32
        dd 25
        dd 18
        dd 11
        dd 4
        dd 5
        dd 12
        dd 19
        dd 26
        dd 33
        dd 40
        dd 48
        dd 41
        dd 34
        dd 27
        dd 20
        dd 13
        dd 6
        dd 14
        dd 21
        dd 28
        dd 35
        dd 42
        dd 49
        dd 50
        dd 43
        dd 36
        dd 29
        dd 22
        dd 30
        dd 37
        dd 44
        dd 51
        dd 52
        dd 45
        dd 38
        dd 46
        dd 53
        dd 54
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        align 16
jpeg_natural_order6:
        dd 0
        dd 1
        dd 8
        dd 16
        dd 9
        dd 2
        dd 3
        dd 10
        dd 17
        dd 24
        dd 32
        dd 25
        dd 18
        dd 11
        dd 4
        dd 5
        dd 12
        dd 19
        dd 26
        dd 33
        dd 40
        dd 41
        dd 34
        dd 27
        dd 20
        dd 13
        dd 21
        dd 28
        dd 35
        dd 42
        dd 43
        dd 36
        dd 29
        dd 37
        dd 44
        dd 45
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        align 16
jpeg_natural_order5:
        dd 0
        dd 1
        dd 8
        dd 16
        dd 9
        dd 2
        dd 3
        dd 10
        dd 17
        dd 24
        dd 32
        dd 25
        dd 18
        dd 11
        dd 4
        dd 12
        dd 19
        dd 26
        dd 33
        dd 34
        dd 27
        dd 20
        dd 28
        dd 35
        dd 36
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        align 16
jpeg_natural_order4:
        dd 0
        dd 1
        dd 8
        dd 16
        dd 9
        dd 2
        dd 3
        dd 10
        dd 17
        dd 24
        dd 25
        dd 18
        dd 11
        dd 19
        dd 26
        dd 27
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        align 16
jpeg_natural_order3:
        dd 0
        dd 1
        dd 8
        dd 16
        dd 9
        dd 2
        dd 10
        dd 17
        dd 18
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        align 16
jpeg_natural_order2:
        dd 0
        dd 1
        dd 8
        dd 9
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
        dd 63
; Generated native x86-64 assembly.
        align 16
jpeg_aritab:
        dq 1511850369
        dq 629539342
        dq 286524176
        dq 134939666
        dq 64488724
        dq 31065623
        dq 15009561
        dq 7276572
        dq 3541278
        dq 1706529
        dq 854819
        dq 396297
        dq 199946
        dq 68876
        dq 1518276495
        dq 1059393572
        dq 754061606
        dq 545002023
        dq 398005032
        dq 293737514
        dq 216995115
        dq 161551917
        dq 120526638
        dq 89921584
        dq 67508529
        dq 50534963
        dq 37755700
        dq 28384310
        dq 21241144
        dq 16064057
        dq 12001083
        dq 9052220
        dq 6824254
        dq 5120575
        dq 3875616
        dq 2885921
        dq 1524704677
        dq 1212950080
        dq 973940545
        dq 787556419
        dq 639576388
        dq 523446853
        dq 430451526
        dq 353905736
        dq 293023049
        dq 242495050
        dq 201011019
        dq 167260237
        dq 140587342
        dq 117846607
        dq 97334064
        dq 81671218
        dq 68105522
        dq 56833587
        dq 47462196
        dq 39598133
        dq 33044790
        dq 27540023
        dq 23083832
        dq 19217465
        dq 16137530
        dq 13319739
        dq 11222845
        dq 9379901
        dq 1527923137
        dq 1292124752
        dq 1093419857
        dq 936920146
        dq 803751251
        dq 691816020
        dq 595150678
        dq 517949527
        dq 447301975
        dq 391006792
        dq 337922888
        dq 295455818
        dq 258690378
        dq 223432267
        dq 196497229
        dq 171978829
        dq 1479692752
        dq 1293701720
        dq 1133400921
        dq 1004360794
        dq 888034651
        dq 783177308
        dq 697980765
        dq 622217046
        dq 1433426392
        dq 1286167135
        dq 1155095392
        dq 1042439265
        dq 941907299
        dq 850681443
        dq 773281373
        dq 1453875423
        dq 1330012517
        dq 1206215270
        dq 1104110439
        dq 1010656360
        dq 928931171
        dq 1378969193
        dq 1276077930
        dq 1178167403
        dq 1096704871
        dq 1445423849
        dq 1357343596
        dq 1267033965
        dq 1435987310
        dq 1347382127
        dq 1511026670
        dq 1428319600
        dq 1508601840
        dq 1511879025
if ~ defined JPEG_RAW_PLUGIN
; Generated native x86-64 assembly.
jpeg_get_small:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp ijg_native_arena_alloc
ijg_native_arena_alloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12, qword[rdi + 24]
        mov rbx, qword[r12 + 8]
        add rbx, 15
        and rbx, -16
        mov eax, 67108864
        sub rax, rbx
        cmp rsi, rax
        jbe ijg_native_LBB1_2
ijg_native_LBB1_1:
        xor ebx, ebx
        jmp ijg_native_LBB1_6
ijg_native_LBB1_2:
        mov r14, rsi
        add r14, rbx
        cmp r14, qword[r12 + 16]
        jbe ijg_native_LBB1_5
        lea r15, [r14 + 65535]
        and r15, -65536
        mov rdi, r15
        call k64_image_resize
        test rax, rax
        js ijg_native_LBB1_1
        mov qword[r12 + 16], r15
ijg_native_LBB1_5:
        mov qword[r12 + 8], r14
        add rbx, qword[r12]
ijg_native_LBB1_6:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
jpeg_get_large:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp ijg_native_arena_alloc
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
        call ijg_native_invalid
ijg_native_invalid:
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
ijg_native_LBB10_1:
        cmp rdx, rcx
        je ijg_native_LBB10_2
        mov dil, byte[rsi + rcx]
        test dil, dil
        je ijg_native_LBB10_3
        mov byte[rax + rcx], dil
        inc rcx
        jmp ijg_native_LBB10_1
ijg_native_LBB10_2:
        mov rcx, rdx
        jmp ijg_native_LBB10_3
ijg_native_LBB10_4:
        mov byte[rax + rcx], 0
        inc rcx
ijg_native_LBB10_3:
        cmp rcx, rdx
        jb ijg_native_LBB10_4
        pop rbp
        ret
k64_read_image_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdx
        mov rax, rdx
        sub rax, 67108864
        setae cl
        neg rax
        test rsi, rsi
        sete dl
        cmp rsi, rax
        seta al
        or dl, cl
        or dl, al
        jne ijg_native_LBB11_8
        mov r14, rsi
        mov r15d, edi
        lea rdi, [rbx + rsi]
        call k64_image_resize
        test rax, rax
        js ijg_native_LBB11_8
        mov r12, rax
        mov edi, r15d
        call k64_image_rewind
        test rax, rax
        jne ijg_native_LBB11_7
        mov dword[rbp - 44], r15d
        mov qword[rbp - 64], rbx
        mov qword[rbp - 56], r12
        add rbx, r12
        xor ecx, ecx
        mov r12d, 65536
ijg_native_LBB11_4:
        mov r15, rcx
        mov r13, r14
        sub r13, rcx
        jbe ijg_native_LBB11_6
        cmp r13, r12
        cmovae r13, r12
        lea rsi, [rbx + r15]
        mov edi, dword[rbp - 44]
        mov rdx, r13
        call k64_image_read
        lea rcx, [r15 + r13]
        cmp rax, r13
        je ijg_native_LBB11_4
ijg_native_LBB11_6:
        cmp r14, r15
        mov rbx, qword[rbp - 64]
        mov rax, qword[rbp - 56]
        je ijg_native_LBB11_9
ijg_native_LBB11_7:
        mov rdi, rbx
        call k64_image_resize
ijg_native_LBB11_8:
        xor eax, eax
ijg_native_LBB11_9:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
k64_jpeg_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, r9d
        mov dword[rbp - 44], r8d
        mov r13, rcx
        mov r14, rdx
        mov r12, rsi
        call k64_read_image_file
        push -1
        pop rbx
        test rax, rax
        je ijg_native_LBB12_4
        mov rsi, rax
        add rsi, r14
        lea rcx, [r14 + r12]
        sub rsp, 8
        mov rdi, rax
        mov rdx, r12
        mov r8, r13
        mov r9d, dword[rbp - 44]
        push 0
        push r15
        push r15
        call ijg_native_decode
        add rsp, 32
        test eax, eax
        je ijg_native_LBB12_2
        mov rdi, r14
        call k64_image_resize
        jmp ijg_native_LBB12_4
ijg_native_LBB12_2:
        xor ebx, ebx
ijg_native_LBB12_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_native_decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1064
        mov r15d, r9d
        mov r14, r8
        mov rax, rsi
        mov r13, rdi
        lea r8, [rbp - 240]
        mov qword[r8 - 24], rdi
        mov qword[r8 - 16], rcx
        mov qword[r8 - 8], rcx
        xorps xmm0, xmm0
        movups dqword[r8], xmm0
        movups dqword[r8 + 16], xmm0
        movups dqword[r8 + 32], xmm0
        movups dqword[r8 + 48], xmm0
        lea rsi, [ijg_native_L__const_decode_errors]
        lea r12, [rbp - 1096]
        mov ecx, 168
        mov rdi, r12
        rep movsb
        mov qword[rbp - 176], rax
        mov qword[rbp - 168], rdx
        lea rax, [ijg_native_input_noop]
        mov qword[rbp - 160], rax
        lea rcx, [ijg_native_input_end]
        mov qword[rbp - 152], rcx
        lea rcx, [ijg_native_input_skip]
        mov qword[rbp - 144], rcx
        lea rcx, [jpeg_resync_to_restart]
        mov qword[rbp - 136], rcx
        mov qword[rbp - 128], rax
        mov rdi, r8
        call k64_jpeg_setjmp
        push -1
        pop rbx
        test eax, eax
        jne ijg_native_LBB13_33
        mov qword[rbp - 88], r13
        lea rax, [rbp - 264]
        lea r13, [rbp - 928]
        mov qword[r13 + 24], rax
        mov qword[r13], r12
        push 90
        pop rsi
        mov edx, 664
        mov rdi, r13
        call jpeg_CreateDecompress
        lea rax, [rbp - 176]
        mov qword[r13 + 40], rax
        push 1
        pop r12
        mov rdi, r13
        mov esi, r12d
        call jpeg_read_header
        cmp eax, 1
        jne ijg_native_LBB13_33
        mov eax, dword[rbp - 880]
        cmp eax, r15d
        ja ijg_native_LBB13_33
        mov ecx, dword[rbp - 876]
        cmp ecx, r15d
        ja ijg_native_LBB13_33
        imul rcx, rax
        mov eax, dword[rbp + 16]
        cmp rcx, rax
        ja ijg_native_LBB13_33
        lea rdi, [rbp - 928]
        mov r15d, dword[rdi + 56]
        xor eax, eax
        cmp r15d, 4
        sete cl
        cmp r15d, 1
        mov al, cl
        lea eax, [rax + rax + 2]
        cmove eax, r15d
        mov dword[rdi + 64], eax
        call jpeg_start_decompress
        test eax, eax
        je ijg_native_LBB13_33
        mov qword[rbp - 120], r14
        mov ebx, dword[rbp - 792]
        mov edi, dword[rbp - 788]
        mov eax, ebx
        mov qword[rbp - 104], rax
        mov eax, dword[rbp - 780]
        mov qword[rbp - 64], rax
        mov eax, dword[rbp + 24]
        mov ecx, ebx
        dec ecx
        mov edx, edi
        lea esi, [rdx - 1]
        mov edx, ecx
        mov dword[rbp - 56], edi
        mov ecx, edi
        mov dword[rbp - 44], ebx
        mov r14d, r12d
ijg_native_LBB13_7:
        mov r8d, ecx
        mov ecx, ebx
        mov edi, ecx
        mov ecx, r8d
        imul rcx, rdi
        cmp rcx, rax
        jbe ijg_native_LBB13_9
        mov edi, r14d
        add r14d, r14d
        lea ebx, [rdx + 2*rdi]
        bsf ecx, r14d
        shr ebx, cl
        lea edi, [rsi + 2*rdi]
        shr edi, cl
        mov ecx, edi
        jmp ijg_native_LBB13_7
ijg_native_LBB13_9:
        mov dword[rbp - 68], r8d
        mov rsi, rcx
        shl rsi, 2
        lea r13, [rbp - 928]
        mov rdi, r13
        call ijg_native_arena_alloc
        mov r12, rax
        mov rsi, qword[rbp - 64]
        imul rsi, qword[rbp - 104]
        mov rdi, r13
        call ijg_native_arena_alloc
        mov qword[rbp - 96], rax
        push -1
        pop rcx
        test r12, r12
        je ijg_native_LBB13_32
        test rax, rax
        je ijg_native_LBB13_32
        mov dword[rbp - 80], r15d
        mov r15, r12
        mov rax, qword[rbp - 64]
        mov ecx, eax
        mov eax, r14d
        dec eax
        mov dword[rbp - 72], eax
        mov dword[rbp - 76], ecx
        imul ecx, r14d
        mov dword[rbp - 52], ecx
        xor eax, eax
        mov qword[rbp - 112], r12
        mov r13, qword[rbp - 88]
        mov r12w, 255
ijg_native_LBB13_12:
        cmp eax, dword[rbp - 56]
        je ijg_native_LBB13_29
        mov dword[rbp - 48], eax
        lea rdi, [rbp - 928]
        lea rsi, [rbp - 96]
        push 1
        pop rdx
        call jpeg_read_scanlines
        cmp eax, 1
        jne ijg_native_LBB13_14
        mov eax, dword[rbp - 48]
        test dword[rbp - 72], eax
        jne ijg_native_LBB13_19
        xor edi, edi
        mov rsi, qword[rbp - 96]
        mov r9d, edi
        mov r8, r15
        mov r10d, dword[rbp - 44]
        mov r11, qword[rbp - 64]
        mov r15d, dword[rbp - 52]
ijg_native_LBB13_17:
        cmp r9d, r10d
        jae ijg_native_LBB13_18
        mov eax, edi
        cmp r11, 4
        je ijg_native_LBB13_23
        cmp dword[rbp - 76], 1
        jne ijg_native_LBB13_27
        movzx eax, byte[rsi + rax]
        imul eax, eax, 65793
        jmp ijg_native_LBB13_28
ijg_native_LBB13_23:
        cmp dword[rbp - 540], 0
        mov cl, byte[rsi + rax + 3]
        je ijg_native_LBB13_25
        mov dl, byte[rsi + rax]
        mov r10b, byte[rsi + rax + 1]
        mov r11b, byte[rsi + rax + 2]
        jmp ijg_native_LBB13_26
ijg_native_LBB13_27:
        movzx ecx, byte[rsi + rax]
        shl ecx, 16
        movzx edx, byte[rsi + rax + 1]
        shl edx, 8
        or edx, ecx
        movzx eax, byte[rsi + rax + 2]
        or eax, edx
        jmp ijg_native_LBB13_28
ijg_native_LBB13_25:
        not cl
        mov dl, byte[rsi + rax]
        mov r10b, byte[rsi + rax + 1]
        not dl
        not r10b
        mov r11b, byte[rsi + rax + 2]
        not r11b
ijg_native_LBB13_26:
        mov eax, r10d
        movzx r10d, r11b
        movzx r15d, al
        movzx eax, dl
        movzx r11d, cl
        imul eax, r11d
        add eax, 127
        xor ecx, ecx
        mov edx, ecx
        div r12w
        mov r13d, eax
        shl r13d, 16
        imul r15d, r11d
        add r15d, 127
        mov eax, r15d
        mov edx, ecx
        div r12w
        movzx r15d, ax
        shl r15d, 8
        imul r10d, r11d
        add r10d, 127
        mov eax, r10d
        mov edx, ecx
        div r12w
        movzx eax, ax
        or eax, r13d
        or eax, r15d
        mov r13, qword[rbp - 88]
        mov r10d, dword[rbp - 44]
        mov r11, qword[rbp - 64]
        mov r15d, dword[rbp - 52]
ijg_native_LBB13_28:
        mov dword[r8], eax
        add r8, 4
        add r9d, r14d
        add edi, r15d
        jmp ijg_native_LBB13_17
ijg_native_LBB13_18:
        mov r15, r8
        mov eax, dword[rbp - 48]
ijg_native_LBB13_19:
        inc eax
        jmp ijg_native_LBB13_12
ijg_native_LBB13_29:
        lea rdi, [rbp - 928]
        call jpeg_finish_decompress
        push -1
        pop rcx
        test eax, eax
        je ijg_native_LBB13_32
        lea rdi, [rbp - 928]
        call jpeg_destroy_decompress
        mov eax, dword[rbp - 80]
        shl eax, 3
        mov rcx, qword[rbp - 120]
        mov qword[rcx], r13
        mov rdx, qword[rbp - 112]
        mov qword[rcx + 8], rdx
        mov dword[rcx + 16], ebx
        mov edx, dword[rbp - 68]
        mov dword[rcx + 20], edx
        mov dword[rcx + 24], eax
        and dword[rcx + 28], 0
        xor ecx, ecx
        mov rax, qword[rbp + 32]
        test rax, rax
        je ijg_native_LBB13_32
        mov edx, dword[rbp - 44]
        mov dword[rax], edx
        mov edx, dword[rbp - 56]
        mov dword[rax + 4], edx
        jmp ijg_native_LBB13_32
ijg_native_LBB13_14:
        push -1
        pop rcx
ijg_native_LBB13_32:
        mov ebx, ecx
ijg_native_LBB13_33:
        mov eax, ebx
        add rsp, 1064
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
k64_jpeg_preview:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        push -1
        pop r13
        cmp r8, 67108863
        ja ijg_native_LBB14_10
        mov r12, rsi
        test rsi, rsi
        je ijg_native_LBB14_10
        mov r15d, r9d
        test r9d, r9d
        je ijg_native_LBB14_10
        mov rbx, r8
        mov r14, rdx
        mov qword[rbp - 48], rcx
        test rdx, rdx
        je ijg_native_LBB14_5
        mov rdi, rbx
        call k64_image_resize
        mov rcx, rbx
        test rax, rax
        jns ijg_native_LBB14_7
        jmp ijg_native_LBB14_10
ijg_native_LBB14_5:
        mov rsi, r12
        mov rdx, rbx
        call k64_read_image_file
        test rax, rax
        je ijg_native_LBB14_10
        mov r14, rax
        add r14, rbx
        lea rcx, [rbx + r12]
ijg_native_LBB14_7:
        sub rsp, 8
        lea r10, [rbp - 56]
        mov rdi, rax
        mov rsi, r14
        mov rdx, r12
        mov r14, qword[rbp - 48]
        mov r8, r14
        mov r9d, 2048
        push r10
        push r15
        push 4194304
        call ijg_native_decode
        add rsp, 32
        test eax, eax
        je ijg_native_LBB14_9
        mov rdi, rbx
        call k64_image_resize
        jmp ijg_native_LBB14_10
ijg_native_LBB14_9:
        mov rax, qword[rbp - 56]
        mov qword[r14 + 32], rax
        xor r13d, r13d
ijg_native_LBB14_10:
        mov eax, r13d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
k64_install_image:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 16]
        mov r13d, dword[rdi + 20]
        imul r13, rax
        lea rcx, [4*r13]
        add rcx, qword[rdi + 8]
        mov r15, rsi
        mov rax, qword[rdi]
        sub rcx, rax
        cmp rsi, rcx
        jbe ijg_native_LBB15_4
        mov r14, rdx
        mov rdi, r15
        call k64_image_resize
        test rax, rax
        js ijg_native_LBB15_2
        mov rax, qword[rbx]
ijg_native_LBB15_4:
        xor r12d, r12d
        xor ecx, ecx
ijg_native_LBB15_5:
        cmp r13, rcx
        je ijg_native_LBB15_6
        mov rdx, qword[rbx + 8]
        mov edx, dword[rdx + 4*rcx]
        mov dword[rax + 4*rcx], edx
        inc rcx
        jmp ijg_native_LBB15_5
ijg_native_LBB15_6:
        mov r14, r15
ijg_native_LBB15_7:
        mov rdi, r14
        call k64_image_resize
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_native_LBB15_2:
        push -1
        pop r12
        jmp ijg_native_LBB15_7
ijg_native_diagnostic:
        test esi, esi
        js ijg_native_LBB16_2
        ret
ijg_native_LBB16_2:
        push rbp
        mov rbp, rsp
        call ijg_native_invalid
ijg_native_reset_error:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        and qword[rax + 128], 0
        and dword[rax + 40], 0
        pop rbp
        ret
ijg_native_input_noop:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
ijg_native_input_end:
        push rbp
        mov rbp, rsp
        call ijg_native_invalid
ijg_native_input_skip:
        test rsi, rsi
        jle ijg_native_LBB20_3
        mov rax, qword[rdi + 40]
        mov rcx, qword[rax + 8]
        sub rcx, rsi
        jb ijg_native_LBB20_4
        mov qword[rax + 8], rcx
        add qword[rax], rsi
ijg_native_LBB20_3:
        ret
ijg_native_LBB20_4:
        push rbp
        mov rbp, rsp
        call ijg_native_invalid
        align 8
ijg_native_L__const_decode_errors:
        dq ijg_native_invalid
        dq ijg_native_diagnostic
        dq 0
        dq 0
        dq ijg_native_reset_error
        dd 0
        db 80 dup 0
        dd 0
        dq 0
        dq 0
        dd 0
        db 4 dup 0
        dq 0
        dd 0
        dd 0
end if
