; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        cmp byte[rdi], 100
        jne cmm_LBB0_4
        cmp byte[rdi + 1], 97
        jne cmm_LBB0_4
        cmp byte[rdi + 2], 101
        jne cmm_LBB0_4
        cmp byte[rdi + 3], 109
        je cmm_LBB0_33
cmm_LBB0_4:
        lea rbx, [frame]
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4096
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        lea rcx, [rax - 4097]
        mov r14b, 1
        cmp rcx, -4084
        jb cmm_LBB0_10
        add rax, rbx
        add rax, -13
        xor ecx, ecx
        lea rdx, [cmm_L_str_6]
cmm_LBB0_6:
        cmp rcx, 13
        je cmm_LBB0_8
        movzx esi, byte[rax + rcx]
        lea edi, [rsi - 65]
        mov r8d, esi
        or r8b, 32
        cmp dil, 26
        movzx edi, r8b
        cmovae edi, esi
        lea rsi, [rcx + 1]
        cmp dil, byte[rcx + rdx]
        mov rcx, rsi
        je cmm_LBB0_6
        jmp cmm_LBB0_10
cmm_LBB0_8:
        call service_state
        test eax, eax
        js cmm_LBB0_33
        xor r14d, r14d
cmm_LBB0_10:
        lea rsi, [cmm_L__const_start_ui_caption]
        push 36
        pop rcx
        lea rdx, [rbp - 80]
        mov rdi, rdx
        rep movsb
        push 13
        pop rbx
        push 35
        pop rcx
        mov rdi, rbx
        mov rsi, rcx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 36569856
        mov ecx, 5243008
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_34
        call service_state
        mov ebx, eax
        test eax, eax
        jle cmm_LBB0_12
cmm_LBB0_20:
        mov dword[published], ebx
        push 15
        pop rbx
        push -1
        pop r14
        mov r15, 1099511627776
        mov r12w, 192
        push 1
        pop r13
cmm_LBB0_21:
        call draw_tabs
cmm_LBB0_22:
        mov esi, 2051
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test al, 1
        jne cmm_LBB0_23
        test al, 2
        jne cmm_LBB0_27
        bt eax, 11
        jae cmm_LBB0_22
        jmp cmm_LBB0_21
cmm_LBB0_23:
        call read_scan
        cmp eax, 1
        je cmm_LBB0_32
        cmp eax, 15
        jne cmm_LBB0_22
        jmp cmm_LBB0_25
cmm_LBB0_27:
        call poll_client
        mov ecx, eax
        and ecx, 65280
        cmp ecx, 767
        ja cmm_LBB0_22
        mov rcx, rax
        and rcx, r15
        je cmm_LBB0_22
        lea ecx, [rax - 2359296]
        cmp ecx, -1835008
        jb cmm_LBB0_22
        xor edx, edx
        div r12w
        mov edx, r13d
        mov ecx, eax
        shl edx, cl
        jmp cmm_LBB0_31
cmm_LBB0_25:
        mov edx, dword[active_tab]
        add edx, edx
        cmp edx, 9
        cmovge edx, r13d
cmm_LBB0_31:
        mov dword[active_tab], edx
        jmp cmm_LBB0_21
cmm_LBB0_32:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_12:
        sete al
        xor r14b, 1
        or r14b, al
        jne cmm_LBB0_16
        lea rdx, [cmm_L_str_7]
        lea rcx, [cmm_L_str_8]
        xor ebx, ebx
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        cmp rax, -3
        jne cmm_LBB0_15
        lea rdx, [cmm_L_str_9]
        lea rcx, [cmm_L_str_8]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
cmm_LBB0_15:
        test rax, rax
        js cmm_LBB0_20
cmm_LBB0_16:
        push 101
        pop r12
        xor ebx, ebx
        push 15
        pop r14
        push 5
        pop r15
cmm_LBB0_17:
        dec r12d
        je cmm_LBB0_20
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call service_state
        test eax, eax
        jle cmm_LBB0_17
        mov ebx, eax
        jmp cmm_LBB0_20
cmm_LBB0_33:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp start_daemon
cmm_LBB0_34:
        call fail
start_daemon:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 13
        pop rdi
        push 82
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea rdi, [cmm_L_str]
        push 40
        pop rsi
        lea rdx, [rbp - 44]
        call memopen
        cmp rax, -4
        jne cmm_LBB1_1
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB1_1:
        mov r14, rax
        test rax, rax
        js cmm_LBB1_22
        lea rdi, [cmm_L_str_1]
        mov esi, 536576
        call create_region
        mov rdi, rax
        mov esi, 536576
        xor edx, edx
        call unpack_icons
        test eax, eax
        jne cmm_LBB1_22
        lea rdi, [cmm_L_str_2]
        mov esi, 97200
        call create_region
        mov rbx, rax
        push 1
        pop rdx
        mov rdi, rax
        mov esi, 97200
        call unpack_icons
        test eax, eax
        jne cmm_LBB1_22
        lea rdi, [cmm_L_str_3]
        mov esi, 97200
        call create_region
        mov r15, rax
        mov rdi, rax
        mov rsi, rbx
        call refresh_icons
        lea rdi, [cmm_L_str_4]
        mov esi, 507
        call create_region
        xor ecx, ecx
        lea rdx, [checkbox_flag]
cmm_LBB1_5:
        cmp rcx, 507
        je cmm_LBB1_6
        mov sil, byte[rcx + rdx]
        mov byte[rax + rcx], sil
        inc rcx
        jmp cmm_LBB1_5
cmm_LBB1_6:
        xor eax, eax
        lea r13, [metadata]
cmm_LBB1_7:
        cmp rax, 36
        je cmm_LBB1_8
        mov ecx, dword[rax + r13]
        mov dword[r14 + rax], ecx
        add rax, 4
        jmp cmm_LBB1_7
cmm_LBB1_8:
        lea rdi, [cmm_L_str_1]
        call publish
        push 2
        pop r12
        test eax, eax
        je cmm_LBB1_16
        lea rdi, [cmm_L_str_2]
        call publish
        test eax, eax
        je cmm_LBB1_16
        lea rdi, [cmm_L_str_3]
        call publish
        test eax, eax
        je cmm_LBB1_16
        lea rdi, [cmm_L_str_4]
        call publish
        test eax, eax
        je cmm_LBB1_16
        lea rdx, [cmm_L_str_5]
        push 10
        pop rdi
        push 41
        pop rsi
        push 8
        pop rcx
        push 36
        pop r8
        call cmm_call
        test rax, rax
        js cmm_LBB1_16
        xor ecx, ecx
cmm_LBB1_14:
        cmp rcx, 36
        je cmm_LBB1_15
        mov edx, dword[rcx + r13]
        mov dword[rax + rcx], edx
        add rcx, 4
        jmp cmm_LBB1_14
cmm_LBB1_15:
        push 1
        pop r12
cmm_LBB1_16:
        mov dword[r14 + 36], r12d
        push 15
        pop r14
        push -1
        pop r12
        push 13
        pop r13
cmm_LBB1_17:
        mov esi, 526336
        mov rdi, r14
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB1_22
        bt eax, 19
        jae cmm_LBB1_20
        mov esi, 184
        mov rdi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB1_20:
        mov rdi, r15
        mov rsi, rbx
        call refresh_icons
        jmp cmm_LBB1_17
cmm_LBB1_22:
        call fail
memopen:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdx
        mov r14d, esi
        call resource_key
        mov rdi, rax
        mov esi, r14d
        mov rdx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp region_open
create_region:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        lea rdx, [rbp - 12]
        call memopen
        test rax, rax
        js cmm_LBB3_2
        cmp dword[rbp - 12], ebx
        jne cmm_LBB3_2
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB3_2:
        test rax, rax
        js cmm_LBB3_4
        mov rdi, rax
        call memclose
cmm_LBB3_4:
        call fail
refresh_icons:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 48
        mov rbx, rsi
        mov r14, rdi
        push 13
        pop rdi
        push 120
        pop rsi
        lea rdx, [rbp - 64]
        push 40
        pop rcx
        xor r8d, r8d
        call cmm_call
        cmp rax, 40
        jne cmm_LBB4_9
        mov eax, -16777216
        mov ecx, dword[rbp - 44]
        or ecx, eax
        or eax, dword[rbp - 56]
        cmp dword[last_work], ecx
        jne cmm_LBB4_3
        cmp dword[last_dark], eax
        jne cmm_LBB4_3
cmm_LBB4_9:
        add rsp, 48
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB4_3:
        mov dword[last_work], ecx
        mov dword[last_dark], eax
        xor edx, edx
cmm_LBB4_4:
        cmp rdx, 24300
        je cmm_LBB4_9
        mov esi, dword[rbx + 4*rdx]
        mov edi, ecx
        cmp esi, -1
        je cmm_LBB4_8
        mov edi, eax
        cmp esi, -3486762
        je cmm_LBB4_8
        mov edi, esi
cmm_LBB4_8:
        mov dword[r14 + 4*rdx], edi
        inc rdx
        jmp cmm_LBB4_4
resource_key:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        xor eax, eax
cmm_LBB5_1:
        cmp rcx, 64
        je cmm_LBB5_3
        movsx rdx, byte[rdi]
        test rdx, rdx
        je cmm_LBB5_3
        shl rdx, cl
        or rax, rdx
        add rcx, 8
        inc rdi
        jmp cmm_LBB5_1
cmm_LBB5_3:
        pop rbp
        ret
fail:
        push rbp
        mov rbp, rsp
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
memclose:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        push 10
        pop rdi
        push 28
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp cmm_call
publish:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call resource_key
        push 10
        pop rdi
        push 93
        pop rsi
        mov rdx, rax
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop rbp
        ret
service_state:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rdi, [cmm_L_str]
        xor ebx, ebx
        lea rdx, [rbp - 12]
        xor esi, esi
        call memopen
        test rax, rax
        js cmm_LBB9_1
        cmp dword[rbp - 12], 40
        jne cmm_LBB9_4
        mov ebx, dword[rax + 36]
cmm_LBB9_4:
        mov rdi, rax
        call memclose
        jmp cmm_LBB9_5
cmm_LBB9_1:
        push -1
        pop rbx
cmm_LBB9_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
draw_tabs:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 728
        call clear_canvas
        lea rsi, [cmm_L_str_10]
        push 1
        pop rdx
        xor edi, edi
        call DrawFlatButton
        lea rsi, [cmm_L_str_11]
        push 2
        pop rdx
        mov edi, 192
        call DrawFlatButton
        lea rsi, [cmm_L_str_12]
        push 4
        pop rdx
        mov edi, 384
        call DrawFlatButton
        lea rsi, [cmm_L_str_13]
        push 8
        pop rdx
        mov edi, 576
        call DrawFlatButton
        cmp dword[published], 0
        je cmm_LBB10_18
        mov eax, dword[active_tab]
        test al, 1
        jne cmm_LBB10_2
        push 75
        pop r15
        push 18
        pop r12
        test al, 2
        jne cmm_LBB10_4
        test al, 4
        lea rax, [cmm_L_str_4]
        lea rdi, [cmm_L_str_3]
        cmove rdi, rax
        jmp cmm_LBB10_6
cmm_LBB10_2:
        mov r15d, 131
        push 32
        pop r12
        lea rdi, [cmm_L_str_1]
        jmp cmm_LBB10_6
cmm_LBB10_4:
        lea rdi, [cmm_L_str_2]
cmm_LBB10_6:
        lea rdx, [rbp - 48]
        xor esi, esi
        call memopen
        test rax, rax
        js cmm_LBB10_18
        mov rbx, rax
        cmp dword[active_tab], 8
        mov eax, dword[rbp - 48]
        jne cmm_LBB10_12
        cmp eax, 507
        jne cmm_LBB10_17
        xor eax, eax
        mov rcx, rbx
cmm_LBB10_10:
        cmp rax, 169
        je cmm_LBB10_19
        movzx edx, word[rcx]
        movzx esi, byte[rcx + 2]
        shl esi, 16
        or esi, edx
        mov dword[rbp + 4*rax - 768], esi
        add rcx, 3
        inc rax
        jmp cmm_LBB10_10
cmm_LBB10_12:
        mov edx, r12d
        imul edx, edx
        mov ecx, edx
        imul ecx, r15d
        shl ecx, 2
        cmp eax, ecx
        jne cmm_LBB10_17
        push 48
        pop r14
        mov eax, r14d
        sub eax, r12d
        shr eax, 1
        mov qword[rbp - 80], rax
        mov dword[rbp - 44], r12d
        mov eax, r12d
        or eax, 1
        mov qword[rbp - 72], rax
        mov eax, r15d
        mov qword[rbp - 88], rax
        shl edx, 2
        mov qword[rbp - 56], rbx
        mov r15, rbx
        xor r13d, r13d
        xor eax, eax
        mov qword[rbp - 64], rdx
cmm_LBB10_14:
        cmp qword[rbp - 88], r13
        je cmm_LBB10_15
        imul ecx, r14d, 768
        movsxd rcx, ecx
        lea rsi, [frame]
        lea rcx, [rsi + 4*rcx]
        movsxd rbx, eax
        lea rax, [rcx + 4*rbx]
        mov rcx, qword[rbp - 80]
        lea rdi, [rax + 4*rcx]
        mov rsi, r15
        mov edx, dword[rbp - 44]
        call draw_sprite
        lea r12, [rbp - 768]
        mov rdi, r12
        mov esi, r13d
        call decimal_text
        lea edi, [rbx + 12]
        mov rax, qword[rbp - 72]
        lea esi, [rax + r14]
        mov edx, 15330802
        mov rcx, r12
        call draw_text
        mov rdx, qword[rbp - 64]
        lea eax, [rbx + 48]
        lea ecx, [r14 + 54]
        cmp ebx, 673
        mov esi, 0
        cmovge eax, esi
        cmovl ecx, r14d
        inc r13
        add r15, rdx
        mov r14d, ecx
        jmp cmm_LBB10_14
cmm_LBB10_17:
        mov rdi, rbx
        call memclose
cmm_LBB10_18:
        lea rcx, [cmm_L_str_14]
        push 10
        pop rdi
        push 52
        pop rsi
        mov edx, 11397364
cmm_LBB10_24:
        call draw_text
        call present_canvas
        add rsp, 728
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB10_19:
        lea rdi, [frame+830948]
        lea rsi, [rbp - 768]
        push 13
        pop rdx
        call draw_sprite
        jmp cmm_LBB10_20
cmm_LBB10_15:
        mov rbx, qword[rbp - 56]
cmm_LBB10_20:
        mov rdi, rbx
        call memclose
        cmp dword[published], 2
        jne cmm_LBB10_22
        lea rcx, [cmm_L_str_15]
        jmp cmm_LBB10_23
cmm_LBB10_22:
        lea rcx, [cmm_L_str_16]
cmm_LBB10_23:
        push 10
        pop rdi
        mov esi, 540
        mov edx, 11320525
        jmp cmm_LBB10_24
DrawFlatButton:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14d, edi
        lea edi, [r14 + 8]
        test dword[active_tab], edx
        mov eax, 2505548
        mov ecx, 3561074
        cmove ecx, eax
        push 8
        pop rsi
        push 28
        pop r8
        mov edx, 176
        call fill_box
        add r14d, 18
        push 14
        pop rsi
        mov edi, r14d
        mov edx, 15330802
        mov rcx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp draw_text
cmm_L_str:
        db 82,69,83,72,77,69,84,65,0
cmm_L_str_1:
        db 73,67,79,78,83,51,50,0
cmm_L_str_2:
        db 73,67,79,78,83,49,56,0
cmm_L_str_3:
        db 73,67,79,78,83,49,56,87,0
cmm_L_str_4:
        db 67,72,69,67,75,66,79,88,0
        align 16
checkbox_flag:
        db 252,212,4,252,212,4,252,212,4,252,212,4,252,212,4,252,212,4,252,212,4,252,212,4,252,212,4,252,212,4,252,212,4,252,212,4,252,200,4,252,220,4,252,200,4,252,200,4,252,200,4,252,200,4,252,200,4,252,200,4,252,200,4,252,200,4,252,200,4,252,200,4,252,200,4,252,180,4,252,220,4,252,200,4,252,200,4,252,200,4,252,200,4,252,188,4,252,188,4,252,188,4,252,180,4,252,169,4,252,169,4,252,180,4,252,180,4,252,212,4,252,200,4,252,200,4,252,200,4,252,188,4,252,188,4,252,180,4,252,180,4,249,152,4,252,242,210,252,242,210,250,165,4,252,180,4,252,212,4,252,180,4,252,169,4,252,169,4,252,180,4,252,180,4,252,180,4,249,152,4,255,255,255,253,253,246,252,249,175,249,152,4,252,180,4,252,212,4,252,169,4,252,242,210,252,242,210,249,152,4,252,180,4,249,152,4,255,255,255,253,253,246,247,224,149,188,100,4,249,152,4,252,169,4,252,212,4,249,152,4,253,253,246,255,255,255,252,220,44,249,152,4,255,255,255,253,253,246,247,224,149,188,100,4,249,152,4,250,159,4,252,169,4,252,212,4,249,152,4,247,224,149,253,253,246,255,255,255,255,255,255,253,253,246,247,224,149,188,100,4,249,152,4,250,159,4,252,169,4,252,169,4,252,212,4,249,152,4,188,100,4,247,224,149,253,253,246,253,253,246,247,224,149,188,100,4,249,152,4,250,159,4,252,169,4,252,169,4,252,169,4,252,200,4,250,165,4,249,152,4,188,100,4,247,224,149,247,224,149,188,100,4,249,152,4,250,159,4,252,169,4,252,169,4,252,169,4,250,159,4,252,200,4,252,169,4,250,159,4,249,152,4,188,100,4,188,100,4,249,152,4,250,159,4,252,169,4,252,169,4,252,169,4,250,159,4,250,159,4,252,200,4,252,169,4,252,169,4,250,159,4,249,152,4,249,152,4,250,159,4,252,169,4,252,169,4,252,169,4,250,159,4,250,159,4,249,152,4,252,180,4,249,152,4,249,152,4,249,152,4,249,152,4,249,152,4,249,152,4,249,152,4,249,152,4,249,152,4,249,152,4,249,152,4,249,152,4
        align 16
metadata:
        dd 131
        dd 32
        dd 75
        dd 18
        dd 75
        dd 18
        dd 13
        dd 13
        dd 507
        dd 1
cmm_L_str_5:
        db 82,69,83,72,65,82,69,95,77,69,84,65,0
cmm_L_str_6:
        db 47,115,121,115,47,64,114,101,115,104,97,114,101,0
        align 16
cmm_L__const_start_ui_caption:
        db 64,82,69,83,72,65,82,69,32,45,32,83,104,97,114,101,100,32,114,101,115,111,117,114,99,101,115,32,115,101,114,118,105,99,101,0
cmm_L_str_7:
        db 47,83,89,83,47,64,82,69,83,72,65,82,69,0
cmm_L_str_8:
        db 100,97,101,109,111,110,0
cmm_L_str_9:
        db 47,80,82,79,71,82,65,77,83,47,82,69,83,72,65,82,69,46,66,73,78,0
cmm_L_str_10:
        db 73,67,79,78,83,51,50,32,32,32,51,50,120,51,50,0
cmm_L_str_11:
        db 73,67,79,78,83,49,56,32,32,32,49,56,120,49,56,0
cmm_L_str_12:
        db 73,67,79,78,83,49,56,87,32,32,49,56,120,49,56,0
cmm_L_str_13:
        db 67,72,69,67,75,66,79,88,32,32,49,51,120,49,51,0
cmm_L_str_14:
        db 83,104,97,114,101,100,32,114,101,115,111,117,114,99,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,111,112,101,110,101,100,46,0
cmm_L_str_15:
        db 78,97,116,105,118,101,32,107,101,121,115,32,111,110,108,121,46,32,78,97,109,101,100,32,114,101,115,111,117,114,99,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,112,117,98,108,105,115,104,101,100,46,0
cmm_L_str_16:
        db 79,112,101,110,32,82,69,83,72,65,82,69,95,77,69,84,65,32,97,110,100,32,116,104,101,32,116,97,98,32,110,97,109,101,115,32,97,115,32,114,101,97,100,45,111,110,108,121,32,115,104,97,114,101,100,32,114,101,103,105,111,110,115,46,0
align 16
cmm_initial:
        align 4
        active_tab = cmm_rw + ($ - cmm_initial)
        dd 1
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
last_work:
        rb 4
        align 4
last_dark:
        rb 4
        align 4
published:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
