; Generated native x86-64 assembly.
        align 4
gcc_gears_LCPI0_0:
        dd 0x3eb2b8c2
gcc_gears_LCPI0_1:
        dd 0x3f060a92
gcc_gears_LCPI0_2:
        dd 0xc0000000
gcc_gears_LCPI0_3:
        dd 0xc1100000
gcc_gears_LCPI0_4:
        dd 0x40833333
gcc_gears_LCPI0_5:
        dd 0xc1c80000
gcc_gears_LCPI0_6:
        dd 0xc0066666
gcc_gears_LCPI0_7:
        dd 0x40866666
gcc_gears_LCPI0_8:
        dd 0x3e99999a
gcc_gears_LCPI0_9:
        dd 0x3c23d70a
gcc_gears_LCPI0_10:
        dd 0x43b40000
gcc_gears_LCPI0_11:
        dd 0xc3b40000
gears_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r13d, r13d
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 26214800
        mov ecx, 6553700
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        je gcc_gears_LBB0_2
gcc_gears_LBB0_1:
        push 1
        pop rbx
gcc_gears_LBB0_36:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gcc_gears_LBB0_2:
        lea rdx, [title]
        push 13
        pop rbx
        push 35
        pop rcx
        mov rdi, rbx
        mov rsi, rcx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push 72
        pop rsi
        push 1
        pop r14
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        call window_buffers
        lea rdi, [cos_x]
        lea rsi, [sin_x]
        movss xmm0, dword[gcc_gears_LCPI0_0]
        call native_sincos
        lea rdi, [cos_y]
        lea rsi, [sin_y]
        movss xmm0, dword[gcc_gears_LCPI0_1]
        call native_sincos
        mov dword[scale], 1065353216
gcc_gears_LBB0_3:
        mov eax, dword[render_height]
        mov ecx, eax
        sub ecx, r13d
        jbe gcc_gears_LBB0_15
        mov r15, r14
        mov r14, rbx
        mov ebx, dword[rows]
        cmp ecx, ebx
        cmovb ebx, ecx
        mov dword[band_rows], ebx
        add eax, 20
        shr eax, 1
        sub eax, r13d
        mov dword[mid_y], eax
        imul ebx, dword[render_width]
        mov rdi, qword[pixels]
        mov esi, ebx
        call clear_words
        mov rdi, qword[depth]
        mov esi, ebx
        call clear_words
        lea rax, [mesh]
        mov qword[mesh_ptr], rax
        movss xmm2, dword[angle]
        xor edi, edi
        movss xmm0, dword[gcc_gears_LCPI0_2]
        movaps xmm1, xmm0
        call gear
        movss xmm0, dword[angle]
        addss xmm0, xmm0
        movss xmm2, dword[gcc_gears_LCPI0_3]
        subss xmm2, xmm0
        push 1
        pop rdi
        movss xmm0, dword[gcc_gears_LCPI0_4]
        movss xmm1, dword[gcc_gears_LCPI0_2]
        call gear
        movss xmm0, dword[angle]
        addss xmm0, xmm0
        movss xmm2, dword[gcc_gears_LCPI0_5]
        subss xmm2, xmm0
        push 2
        pop rdi
        movss xmm0, dword[gcc_gears_LCPI0_6]
        movss xmm1, dword[gcc_gears_LCPI0_7]
        call gear
        test r13d, r13d
        jne gcc_gears_LBB0_11
        mov rdi, qword[pixels]
        imul esi, dword[render_width], 20
        call clear_words
        cmp dword[render_width], 354
        jae gcc_gears_LBB0_6
gcc_gears_LBB0_11:
        mov rax, qword[pixels]
        cmp byte[fullscreen], 0
        mov rbx, r14
        je gcc_gears_LBB0_12
        mov r8d, r13d
        mov r9d, dword[band_rows]
        mov rdi, rbx
        push 28
        pop rsi
        mov r14, r15
        mov rdx, r15
        mov rcx, rax
        call native_call
        test rax, rax
        jne gcc_gears_LBB0_17
        add r13d, dword[band_rows]
        jmp gcc_gears_LBB0_3
gcc_gears_LBB0_15:
        mov rdi, rbx
        push 28
        pop rsi
        push 2
        pop rdx
        mov rcx, r14
        xor r8d, r8d
        xor r9d, r9d
        jmp gcc_gears_LBB0_16
gcc_gears_LBB0_12:
        mov edx, 192
        mov ecx, 224
        mov r8d, 400
        mov r9d, 400
        mov r14, r15
        mov rdi, r15
        mov rsi, rax
gcc_gears_LBB0_16:
        call native_call
        test rax, rax
        je gcc_gears_LBB0_19
gcc_gears_LBB0_17:
        cmp byte[fullscreen], 1
        jne gcc_gears_LBB0_1
        call leave_screen
        xor r13d, r13d
        jmp gcc_gears_LBB0_3
gcc_gears_LBB0_19:
        mov esi, 2065
        push 15
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        jne gcc_gears_LBB0_34
        mov rax, qword[Fps.timerend]
        test rax, rax
        je gcc_gears_LBB0_22
        mov rcx, qword[Fps.time2]
        jmp gcc_gears_LBB0_23
gcc_gears_LBB0_22:
        mov qword[Fps.time2], rdx
        mov rcx, rdx
        mov rax, rdx
gcc_gears_LBB0_23:
        movss xmm1, dword[gcc_gears_LCPI0_10]
        movss xmm2, dword[gcc_gears_LCPI0_11]
        mov rsi, rdx
        sub rsi, rcx
        mov ecx, dword[Fps.fps1]
        cmp rsi, 99
        ja gcc_gears_LBB0_25
        inc ecx
        jmp gcc_gears_LBB0_26
gcc_gears_LBB0_25:
        mov dword[fps_value], ecx
        mov qword[Fps.time2], rdx
        xor ecx, ecx
gcc_gears_LBB0_26:
        mov dword[Fps.fps1], ecx
        mov ecx, edx
        sub ecx, eax
        mov qword[Fps.timerend], rdx
        cvtsi2ss xmm0, rcx
        mulss xmm0, dword[gcc_gears_LCPI0_8]
        addss xmm0, dword[gcc_gears_LCPI0_9]
        addss xmm0, dword[angle]
gcc_gears_LBB0_27:
        ucomiss xmm0, xmm1
        jb gcc_gears_LBB0_29
        addss xmm0, xmm2
        jmp gcc_gears_LBB0_27
gcc_gears_LBB0_29:
        movss dword[angle], xmm0
        bt r12d, 11
        jae gcc_gears_LBB0_31
        mov edi, dword[render_width]
        mov esi, dword[render_height]
        call reshape
gcc_gears_LBB0_31:
        mov r13d, 0
        test r12b, 1
        je gcc_gears_LBB0_3
        xor r13d, r13d
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        cmp edx, 33
        je gcc_gears_LBB0_37
        cmp edx, 1
        jne gcc_gears_LBB0_3
        jmp gcc_gears_LBB0_34
gcc_gears_LBB0_6:
        mov ebx, 300
        xor r12d, r12d
gcc_gears_LBB0_7:
        cmp r12, 4
        je gcc_gears_LBB0_8
        lea rax, [gcc_gears_L_str]
        movsx esi, byte[r12 + rax]
        mov edi, ebx
        mov edx, 16777215
        xor ecx, ecx
        call glyph
        inc r12
        add ebx, 6
        jmp gcc_gears_LBB0_7
gcc_gears_LBB0_8:
        mov r12d, 348
        mov ebx, dword[fps_value]
gcc_gears_LBB0_9:
        cmp r12d, 324
        je gcc_gears_LBB0_11
        mov eax, ebx
        xor edx, edx
        push 10
        pop rcx
        div ecx
        or edx, 48
        mov ebx, eax
        mov edi, r12d
        mov esi, edx
        mov edx, 16448250
        mov ecx, 5592405
        call glyph
        add r12d, -6
        jmp gcc_gears_LBB0_9
gcc_gears_LBB0_37:
        cmp byte[fullscreen], 1
        jne gcc_gears_LBB0_39
gcc_gears_LBB0_38:
        call leave_screen
        jmp gcc_gears_LBB0_3
gcc_gears_LBB0_39:
        mov rdi, rbx
        push 28
        pop r15
        mov rsi, r15
        push 6
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        cmp rax, -2
        jne gcc_gears_LBB0_41
        mov rdi, rbx
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov edx, 50332672
gcc_gears_LBB0_41:
        test rax, rax
        jne gcc_gears_LBB0_3
        mov r12d, edx
        and r12d, 65535
        sete al
        cmp edx, 1376256
        setb cl
        or cl, al
        cmp r12d, 8001
        setae al
        or al, cl
        cmp al, 1
        je gcc_gears_LBB0_38
        mov ebx, edx
        shr ebx, 16
        mov byte[fullscreen], 1
        mov edi, r12d
        mov esi, ebx
        mov r15, rdx
        call reshape
        mov eax, 160000
        xor edx, edx
        div r12d
        movzx r12d, r15w
        mov r15d, eax
gcc_gears_LBB0_44:
        mov dword[rows], ebx
        cmp ebx, r15d
        jbe gcc_gears_LBB0_48
        mov ebx, ebx
        imul rbx, r12
        lea rdx, [8*rbx]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        jg gcc_gears_LBB0_46
        mov ebx, dword[rows]
        shr ebx, 1
        jmp gcc_gears_LBB0_44
gcc_gears_LBB0_48:
        mov dword[rows], r15d
        push 13
        pop rbx
        jmp gcc_gears_LBB0_3
gcc_gears_LBB0_46:
        mov qword[pixels], rax
        lea rax, [rax + 4*rbx]
        mov qword[depth], rax
        push 13
        pop rbx
        jmp gcc_gears_LBB0_3
gcc_gears_LBB0_34:
        xor ebx, ebx
        cmp byte[fullscreen], 1
        jne gcc_gears_LBB0_36
        call leave_screen
        jmp gcc_gears_LBB0_36
window_buffers:
        push rbp
        mov rbp, rsp
        lea rax, [window_frame]
        mov qword[pixels], rax
        lea rax, [window_depth]
        mov qword[depth], rax
        mov eax, 400
        mov dword[rows], eax
        mov dword[render_width], eax
        mov dword[render_height], eax
        mov dword[mid_x], 200
        mov dword[focal_x], 1139895263
        mov dword[focal_y], 1139104173
        pop rbp
        ret
        align 4
gcc_gears_LCPI2_0:
        dd 0x3c8efa35
rotate:
        push rbp
        mov rbp, rsp
        mulss xmm0, dword[gcc_gears_LCPI2_0]
        pop rbp
        jmp native_sincos
leave_screen:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 28
        pop rsi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        lea rax, [window_frame]
        cmp qword[pixels], rax
        je gcc_gears_LBB3_2
        push 13
        pop rdi
        push 57
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
gcc_gears_LBB3_2:
        mov byte[fullscreen], 0
        pop rbp
        jmp window_buffers
        align 4
gcc_gears_LCPI4_0:
        dd 0x3f9a827a
reshape:
        push rbp
        mov rbp, rsp
        mov dword[render_width], edi
        cvtsi2ss xmm0, esi
        mov dword[render_height], esi
        movss xmm1, dword[gcc_gears_LCPI4_0]
        mulss xmm0, xmm1
        movss dword[focal_x], xmm0
        add esi, -20
        cvtsi2ss xmm0, rsi
        shr edi, 1
        mov dword[mid_x], edi
        mulss xmm0, xmm1
        movss dword[focal_y], xmm0
        pop rbp
        ret
gear:
        push rbp
        mov rbp, rsp
        movss dword[offset_x], xmm0
        movss dword[offset_y], xmm1
        mov eax, edi
        shl rax, 10
        lea rcx, [palette]
        add rcx, rax
        mov qword[color_table], rcx
        lea rdi, [cos_w]
        lea rsi, [sin_w]
        movaps xmm0, xmm2
        call rotate
        mov rdi, qword[pixels]
        mov rsi, qword[depth]
        pop rbp
        jmp draw_mesh
glyph:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, edi
        shl rax, 2
        add rax, qword[pixels]
        lea esi, [rsi + 8*rsi]
        push 8
        pop rdi
        xor r8d, r8d
        lea r9, [font6]
gcc_gears_LBB6_1:
        cmp r8, 9
        je gcc_gears_LBB6_6
        lea r10d, [rsi + r8]
        movzx r10d, byte[r10 + r9]
        mov r11d, dword[render_width]
        imul r11d, edi
        lea r11, [rax + 4*r11]
        xor ebx, ebx
gcc_gears_LBB6_3:
        cmp rbx, 6
        je gcc_gears_LBB6_4
        bt r10d, ebx
        mov r14d, edx
        cmovae r14d, ecx
        mov dword[r11 + 4*rbx], r14d
        inc rbx
        jmp gcc_gears_LBB6_3
gcc_gears_LBB6_4:
        inc r8
        inc edi
        jmp gcc_gears_LBB6_1
gcc_gears_LBB6_6:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
title:
        db 71,101,97,114,115,32,40,70,32,45,32,102,117,108,108,32,115,99,114,101,101,110,44,32,69,83,67,32,45,32,101,120,105,116,41,0
gcc_gears_L_str:
        db 70,80,83,58,0
virtual at gear_data_end
        align 4
fullscreen:
        rb 1
        align 4
angle:
        rb 4
        align 4
render_width:
        dd 0
        align 4
render_height:
        rb 4
        align 4
band_rows:
        dd 0
        align 4
mid_x:
        dd 0
        align 4
mid_y:
        dd 0
        align 4
focal_x:
        dd 0x00000000
        align 4
focal_y:
        dd 0x00000000
        align 16
window_frame:
        rb 640000
        align 8
pixels:
        rb 8
        align 8
depth:
        rb 8
        align 4
rows:
        rb 4
        align 4
fps_value:
        rb 4
        align 8
Fps.time2:
        rb 8
        align 8
Fps.timerend:
        rb 8
        align 4
Fps.fps1:
        rb 4
assert $ <= 0x1007fc000
end virtual
