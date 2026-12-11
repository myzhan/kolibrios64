; Generated native x86-64 assembly.
kfm_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        lea rdi, [media_generation]
        call read_volumes
        mov qword[volume_mask], rax
        xor ecx, ecx
        bsf r14, rax
        cmove r14d, ecx
        lea rdi, [panes]
        mov esi, r14d
        call set_volume
        lea rdi, [panes+262304]
        mov esi, r14d
        call set_volume
        mov al, byte[rbx]
        cmp al, 47
        jne kfm_LBB0_13
kfm_LBB0_1:
        lea rdi, [panes]
        mov esi, 128
        mov rdx, rbx
        call copy_text
        mov ebx, eax
        mov dword[panes+148], 1
        xor r14d, r14d
        mov r13, qword[volume_mask]
        push 1
        pop r12
        lea r15, [rbp - 52]
kfm_LBB0_2:
        cmp r14, 52
        je kfm_LBB0_50
        bt r13, r14
        jae kfm_LBB0_7
        mov rdi, r15
        mov esi, r14d
        call volume_path
        mov ecx, eax
        xor edx, edx
        lea rdi, [panes]
kfm_LBB0_5:
        cmp rcx, rdx
        je kfm_LBB0_8
        mov sil, byte[rdx + rdi]
        cmp sil, byte[rbp + rdx - 52]
        lea rdx, [rdx + 1]
        je kfm_LBB0_5
kfm_LBB0_7:
        inc r14
        jmp kfm_LBB0_2
kfm_LBB0_8:
        mov dword[panes+144], r14d
        mov dword[panes+148], eax
kfm_LBB0_9:
        cmp ebx, eax
        jbe kfm_LBB0_12
        dec ebx
        cmp byte[rbx + rdi], 47
        jne kfm_LBB0_12
        mov byte[rbx + rdi], 0
        mov eax, dword[panes+148]
        jmp kfm_LBB0_9
kfm_LBB0_12:
        lea rdi, [panes]
        call load_pane
        jmp kfm_LBB0_15
kfm_LBB0_13:
        and al, -4
        cmp al, 48
        jne kfm_LBB0_15
        cmp byte[rbx + 1], 58
        je kfm_LBB0_1
kfm_LBB0_15:
        push 1
        pop r15
        call paint
        push 20
        pop rbx
kfm_LBB0_16:
        push 15
        pop rdi
        push 11
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        call update_media
        mov r13d, eax
        mov r12, r14
        test r14b, 1
        je kfm_LBB0_19
        call key_event
        cmp eax, 256
        setb cl
        test ax, ax
        sets dl
        or dl, cl
        jne kfm_LBB0_19
        mov r13d, eax
        shr r13d, 8
        and qword[last_click], 0
        movzx r14d, al
        call kfm_modifiers
        mov edi, r13d
        mov esi, r14d
        push 20
        pop rbx
        mov edx, eax
        call on_key
        mov r13d, r15d
        test eax, eax
        jne kfm_LBB0_49
kfm_LBB0_19:
        test r12b, 2
        je kfm_LBB0_44
        call click_event
        mov r13d, r15d
        test eax, eax
        js kfm_LBB0_44
        movzx edx, ax
        cmp edx, 800
        setae cl
        cmp eax, 28835840
        setae sil
        or sil, cl
        mov r13d, r15d
        jne kfm_LBB0_44
        mov ecx, eax
        shr ecx, 16
        mov esi, dword[dialog]
        lea edi, [rax - 10813440]
        cmp edi, 7864319
        ja kfm_LBB0_31
        cmp esi, 2
        jne kfm_LBB0_31
        lea edi, [rdx - 128]
        cmp edi, 147
        ja kfm_LBB0_31
        add ecx, -165
        mov eax, ecx
        xor edx, edx
        push 24
        pop rcx
        div ecx
        add eax, dword[volume_scroll]
        mov rcx, qword[disk_choices]
kfm_LBB0_26:
        add eax, -1
        jae kfm_LBB0_29
        test rcx, rcx
        je kfm_LBB0_29
        lea rdx, [rcx - 1]
        and rcx, rdx
        jmp kfm_LBB0_26
kfm_LBB0_29:
        mov r13d, r15d
        test rcx, rcx
        je kfm_LBB0_44
        bsf rax, rcx
        mov dword[volume_choice], eax
        push 28
        pop rdi
        xor esi, esi
        call dialog_key
kfm_LBB0_43:
        mov r13d, r15d
        jmp kfm_LBB0_44
kfm_LBB0_31:
        mov r13d, r15d
        test esi, esi
        jne kfm_LBB0_44
        cmp eax, 26738687
        jbe kfm_LBB0_34
        xor edx, edx
        mov cx, 100
        div cx
        movzx eax, ax
        lea rcx, [on_click.keys]
        mov edi, dword[rcx + 4*rax]
        xor esi, esi
        xor edx, edx
        call on_key
        mov r13d, r15d
        test eax, eax
        je kfm_LBB0_44
        jmp kfm_LBB0_49
kfm_LBB0_34:
        xor edi, edi
        cmp edx, 400
        setae dil
        mov dword[active], edi
        cmp eax, 2097151
        ja kfm_LBB0_36
        call choose_disk
        jmp kfm_LBB0_43
kfm_LBB0_36:
        add eax, -25690112
        mov r13d, r15d
        cmp eax, -22282240
        jb kfm_LBB0_44
        xor eax, eax
        cmp edx, 400
        setae al
        imul rsi, rax, 262304
        add ecx, -52
        mov eax, ecx
        xor edx, edx
        push 17
        pop rcx
        div ecx
        mov r14d, eax
        lea rax, [panes]
        add r14d, dword[rsi + rax + 136]
        mov r13d, r15d
        cmp r14d, dword[rsi + rax + 128]
        jae kfm_LBB0_44
        lea rax, [panes]
        add rsi, rax
        mov dword[rsi + 132], r14d
        call clock_ticks
        mov rcx, qword[last_click]
        test rcx, rcx
        setne dl
        mov rsi, rax
        sub rsi, rcx
        cmp rsi, 36
        setl sil
        and sil, dl
        mov ecx, dword[active]
        cmp sil, 1
        jne kfm_LBB0_42
        cmp dword[clicked_pane], ecx
        jne kfm_LBB0_42
        cmp dword[clicked_row], r14d
        jne kfm_LBB0_42
        and qword[last_click], 0
        xor edi, edi
        call open_item
        jmp kfm_LBB0_43
kfm_LBB0_44:
        test r12b, 8
        je kfm_LBB0_47
        lea rdi, [rbp - 44]
        call kfm_scroll
        mov edx, dword[rbp - 44]
        movzx ecx, dx
        cmp dword[dialog], 0
        sete sil
        cmp ecx, 800
        setb dil
        add edx, -3407872
        cmp edx, 22282240
        setb dl
        and dl, dil
        test eax, eax
        setne dil
        and dil, sil
        and dil, dl
        cmp dil, 1
        jne kfm_LBB0_47
        xor edx, edx
        cmp ecx, 400
        setae dl
        and qword[last_click], 0
        mov dword[active], edx
        imul rdi, rdx, 262304
        lea rcx, [panes]
        add rdi, rcx
        lea esi, [rax + 2*rax]
        call move_selection
        mov r13d, r15d
kfm_LBB0_47:
        test r13d, r13d
        je kfm_LBB0_16
        call paint
        jmp kfm_LBB0_16
kfm_LBB0_42:
        mov dword[clicked_pane], ecx
        mov dword[clicked_row], r14d
        mov qword[last_click], rax
        jmp kfm_LBB0_43
kfm_LBB0_49:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB0_50:
        mov eax, r12d
        lea rdi, [panes]
        jmp kfm_LBB0_9
read_volumes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        call kfm_media
        mov r15d, eax
        xor r12d, r12d
        push 13
        pop rbx
        push 73
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        push 74
        pop rsi
        push 4
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r14, r14
        cmovle r14, r12
        shl r14, 4
        or r14, r15
        test rax, rax
        cmovle rax, r12
        shl rax, 14
        or rax, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
set_volume:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov dword[rdi + 144], esi
        call volume_path
        mov dword[rbx + 148], eax
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp load_pane
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        xor edi, edi
        xor esi, esi
        mov edx, 800
        mov ecx, 440
        mov r8d, 1582386
        call kfm_box
        xor edi, edi
        call paint_pane
        push 1
        pop rdi
        call paint_pane
        mov rcx, qword[status]
        test rcx, rcx
        je kfm_LBB3_2
        push 12
        pop rdi
        mov esi, 390
        mov edx, 16766604
        call kfm_text
kfm_LBB3_2:
        push 4
        pop rbx
        xor r12d, r12d
        push 92
        pop r14
        push 26
        pop r15
        lea r13, [commands.rel]
kfm_LBB3_3:
        cmp r12, 32
        je kfm_LBB3_4
        mov edi, ebx
        mov esi, 408
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 2505548
        call kfm_box
        movsxd rcx, dword[r12 + r13]
        add rcx, r13
        lea edi, [rbx + 5]
        mov esi, 413
        mov edx, 15330802
        call kfm_text
        add r12, 4
        add ebx, 100
        jmp kfm_LBB3_3
kfm_LBB3_4:
        cmp dword[dialog], 0
        je kfm_LBB3_36
        push 112
        pop rdi
        push 124
        pop rsi
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        mov eax, dword[dialog]
        cmp eax, 7
        je kfm_LBB3_29
        cmp eax, 2
        je kfm_LBB3_14
        cmp eax, 3
        je kfm_LBB3_31
        cmp eax, 4
        je kfm_LBB3_9
        cmp eax, 1
        jne kfm_LBB3_32
        mov ebx, 138
        xor r14d, r14d
        lea r15, [help.rel]
kfm_LBB3_12:
        cmp r14, 28
        je kfm_LBB3_36
        movsxd rcx, dword[r14 + r15]
        add rcx, r15
        mov edi, 128
        mov esi, ebx
        mov edx, 15330802
        call kfm_text
        add r14, 4
        add ebx, 20
        jmp kfm_LBB3_12
kfm_LBB3_14:
        cmp dword[dialog_pane], 0
        lea rax, [kfm_L_str_22]
        lea rcx, [kfm_L_str_21]
        cmove rcx, rax
        mov edi, 128
        mov esi, 138
        mov edx, 11397364
        call kfm_text
        xor ebx, ebx
        mov r14d, 165
        lea r15, [rbp - 176]
        push 16
        pop r12
        xor eax, eax
kfm_LBB3_15:
        cmp rbx, 51
        ja kfm_LBB3_17
        cmp r14d, 285
        jge kfm_LBB3_17
        mov rcx, qword[disk_choices]
        bt rcx, rbx
        jae kfm_LBB3_20
        lea r13d, [rax + 1]
        cmp eax, dword[volume_scroll]
        jb kfm_LBB3_28
        mov rdi, r15
        cmp rbx, 45
        ja kfm_LBB3_24
        mov esi, ebx
        call volume_path
        jmp kfm_LBB3_25
kfm_LBB3_20:
        mov r13d, eax
        jmp kfm_LBB3_28
kfm_LBB3_24:
        mov esi, r12d
        lea rdx, [kfm_L_str_23]
        call copy_text
        movzx eax, byte[rbp - 162]
        add eax, ebx
        add al, -46
        mov byte[rbp - 162], al
kfm_LBB3_25:
        mov eax, dword[volume_choice]
        cmp rbx, rax
        jne kfm_LBB3_27
        mov edi, 128
        mov esi, r14d
        mov edx, 148
        push 22
        pop rcx
        mov r8d, 3561074
        call kfm_box
kfm_LBB3_27:
        lea esi, [r14 + 3]
        mov edi, 140
        mov edx, 15330802
        mov rcx, r15
        call kfm_text
        add r14d, 24
kfm_LBB3_28:
        inc rbx
        mov eax, r13d
        jmp kfm_LBB3_15
kfm_LBB3_17:
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js kfm_LBB3_36
        lea rcx, [kfm_L_str_24]
        mov edi, 300
        mov esi, 165
        jmp kfm_LBB3_34
kfm_LBB3_9:
        lea rcx, [kfm_L_str_27]
        jmp kfm_LBB3_33
kfm_LBB3_31:
        lea rcx, [kfm_L_str_25]
        mov edi, 128
        mov esi, 138
        mov edx, 11397364
        call kfm_text
        push 22
        pop rcx
        mov edi, 128
        mov esi, 168
        mov edx, 540
        mov r8d, 1582386
        call kfm_box
        lea rsi, [prompt]
        lea rbx, [rbp - 176]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        mov edi, 132
        mov esi, 171
        mov edx, 15330802
        mov rcx, rbx
        call kfm_text
        lea rcx, [kfm_L_str_26]
        mov edi, 128
        mov esi, 212
        jmp kfm_LBB3_34
kfm_LBB3_32:
        cmp eax, 5
        lea rax, [kfm_L_str_28]
        lea rcx, [kfm_L_str_29]
        cmove rcx, rax
kfm_LBB3_33:
        mov edi, 128
        mov esi, 144
        mov edx, 11397364
        call kfm_text
        lea rcx, [kfm_L_str_30]
        mov edi, 128
        mov esi, 192
kfm_LBB3_34:
        mov edx, 11320525
kfm_LBB3_35:
        call kfm_text
kfm_LBB3_36:
        mov edi, 800
        mov esi, 440
        call present
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB3_29:
        lea rsi, [info_path]
        lea rbx, [rbp - 176]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm_L_str_38]
        mov edi, 128
        mov esi, 138
        mov edx, 11397364
        call kfm_text
        mov edi, 128
        mov esi, 163
        mov edx, 15330802
        mov rcx, rbx
        call kfm_text
        lea rcx, [kfm_L_str_39]
        mov edi, 128
        mov esi, 191
        mov edx, 11320525
        call kfm_text
        mov rsi, qword[totals+8]
        mov rdi, rbx
        call decimal
        mov edi, 260
        mov esi, 191
        mov edx, 15330802
        mov rcx, rbx
        call kfm_text
        lea rcx, [kfm_L_str_40]
        mov edi, 128
        mov esi, 213
        mov edx, 11320525
        call kfm_text
        mov rsi, qword[totals+16]
        mov rdi, rbx
        call decimal
        mov edi, 260
        mov esi, 213
        mov edx, 15330802
        mov rcx, rbx
        call kfm_text
        lea rcx, [kfm_L_str_4]
        mov edi, 128
        mov esi, 235
        mov edx, 11320525
        call kfm_text
        mov rsi, qword[totals]
        mov rdi, rbx
        call decimal
        mov edi, 260
        mov esi, 235
        mov edx, 15330802
        mov rcx, rbx
        call kfm_text
        cmp dword[totals+24], 0
        je kfm_LBB3_36
        lea rcx, [kfm_L_str_41]
        mov edi, 128
        mov esi, 264
        mov edx, 16766604
        jmp kfm_LBB3_35
update_media:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r14, [rbp - 48]
        and qword[r14], 0
        mov rdi, r14
        call read_volumes
        mov rbx, rax
        mov rcx, qword[r14]
        cmp rcx, qword[media_generation]
        jne kfm_LBB4_2
        xor eax, eax
        cmp rbx, qword[volume_mask]
        je kfm_LBB4_5
kfm_LBB4_2:
        mov qword[media_generation], rcx
        mov qword[volume_mask], rbx
        and dword[dialog], 0
        and qword[last_click], 0
        bsf r12, rbx
        xor r13d, r13d
        lea r14, [panes]
kfm_LBB4_3:
        cmp r13, 524608
        je kfm_LBB4_4
        lea r15, [r14 + r13]
        mov cl, byte[r13 + r14 + 144]
        push 1
        pop rax
        shl rax, cl
        test rbx, rbx
        je kfm_LBB4_8
        mov esi, r12d
        and rax, rbx
        je kfm_LBB4_11
kfm_LBB4_8:
        mov rdi, r15
        call load_pane
        cmp dword[r13 + r14 + 152], 0
        je kfm_LBB4_12
        mov eax, dword[r13 + r14 + 148]
        add rax, r13
        cmp byte[r14 + rax], 0
        je kfm_LBB4_12
        mov esi, dword[r15 + 144]
kfm_LBB4_11:
        mov rdi, r15
        call set_volume
kfm_LBB4_12:
        add r13, 262304
        jmp kfm_LBB4_3
kfm_LBB4_4:
        push 1
        pop rax
kfm_LBB4_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
kfm_LCPI5_0:
        db 8 dup 0
        dq 1
on_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        cmp dword[dialog], 0
        je kfm_LBB5_2
        call dialog_key
        jmp kfm_LBB5_68
kfm_LBB5_2:
        mov r14d, edx
        and qword[status], 0
        mov eax, dword[active]
        test r14b, 8
        sete cl
        lea edx, [rdi - 59]
        cmp edx, 2
        setae dl
        or dl, cl
        jne kfm_LBB5_4
        xor eax, eax
        cmp edi, 60
        sete al
        mov edi, eax
        call choose_disk
        jmp kfm_LBB5_68
kfm_LBB5_4:
        imul rcx, rax, 262304
        lea rbx, [panes]
        add rbx, rcx
        test r14b, 8
        sete cl
        cmp edi, 28
        setne dl
        or dl, cl
        jne kfm_LBB5_20
        mov rdi, rbx
        call marked_count
        mov r14d, eax
        test eax, eax
        je kfm_LBB5_29
kfm_LBB5_6:
        pxor xmm0, xmm0
        movdqa dqword[totals+16], xmm0
        movdqa dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 128
        mov rdx, rbx
        call copy_text
        lea r12, [rbx + 160]
        xor r15d, r15d
        lea r13, [source_path]
kfm_LBB5_7:
        mov eax, dword[rbx + 128]
        cmp r15, rax
        jae kfm_LBB5_26
        cmp byte[r12 + 14], 0
        je kfm_LBB5_10
kfm_LBB5_9:
        inc r15
        add r12, 256
        jmp kfm_LBB5_7
kfm_LBB5_10:
        test r14d, r14d
        je kfm_LBB5_12
        cmp byte[r12 + 13], 0
        je kfm_LBB5_9
        jmp kfm_LBB5_13
kfm_LBB5_12:
        mov eax, dword[rbx + 132]
        cmp r15, rax
        jne kfm_LBB5_9
kfm_LBB5_13:
        mov rdi, r13
        mov rsi, rbx
        mov rdx, r12
        call item_path
        test eax, eax
        je kfm_LBB5_18
        test r14d, r14d
        jne kfm_LBB5_16
        lea rdi, [info_path]
        mov esi, 128
        mov rdx, r13
        call copy_text
kfm_LBB5_16:
        cmp byte[r12 + 12], 0
        je kfm_LBB5_19
        inc qword[totals+16]
        mov rdi, r13
        xor esi, esi
        call count_directory
        jmp kfm_LBB5_9
kfm_LBB5_18:
        mov dword[totals+24], 1
        jmp kfm_LBB5_9
kfm_LBB5_19:
        movaps xmm0, dqword[kfm_LCPI5_0]
        movlps xmm0, qword[r12]
        paddq xmm0, dqword[totals]
        movdqa dqword[totals], xmm0
        jmp kfm_LBB5_9
kfm_LBB5_20:
        test r14b, 7
        sete cl
        cmp edi, 17
        setne dl
        or dl, cl
        jne kfm_LBB5_27
        call current
        test rax, rax
        je kfm_LBB5_68
        cmp byte[rax + 12], 0
        jne kfm_LBB5_68
        lea r15, [source_path]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, rax
        call item_path
        test eax, eax
        je kfm_LBB5_51
        lea rdi, [rbp - 173]
        mov byte[rdi - 3], 92
        and r14d, 4
        xor eax, eax
        cmp r14d, 1
        adc al, 115
        mov byte[rdi - 2], al
        mov byte[rdi - 1], 32
        push 125
        pop rsi
        mov rdx, r15
        call copy_text
        mov eax, eax
        lea rbx, [kfm_L_str_53]
        cmp byte[rax + r15], 0
        jne kfm_LBB5_52
        lea rdx, [kfm_L_str_52]
        push 10
        pop rdi
        push 26
        pop rsi
        lea rcx, [rbp - 176]
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm_LBB5_52
        jmp kfm_LBB5_68
kfm_LBB5_26:
        mov dword[dialog], 7
        jmp kfm_LBB5_68
kfm_LBB5_27:
        test r14b, 4
        sete dl
        lea ecx, [rdi - 61]
        cmp ecx, 4
        setae sil
        or sil, dl
        jne kfm_LBB5_31
        mov dword[rbx + 140], ecx
        mov rdi, rbx
        call arrange
        and qword[rbx + 132], 0
        jmp kfm_LBB5_68
kfm_LBB5_29:
        cmp dword[rbx + 128], 0
        je kfm_LBB5_68
        mov eax, dword[rbx + 132]
        shl rax, 8
        cmp byte[rbx + rax + 174], 0
        je kfm_LBB5_6
        jmp kfm_LBB5_68
kfm_LBB5_31:
        test r14b, 4
        sete cl
        cmp edi, 19
        setne dl
        or dl, cl
        jne kfm_LBB5_33
        mov rdi, rbx
        call load_pane
        jmp kfm_LBB5_68
kfm_LBB5_33:
        test r14b, 4
        je kfm_LBB5_41
        cmp edi, 78
        je kfm_LBB5_37
        cmp edi, 74
        je kfm_LBB5_53
        cmp edi, 30
        jne kfm_LBB5_54
kfm_LBB5_37:
        push 1
kfm_LBB5_38:
        pop rsi
        mov rdi, rbx
        jmp kfm_LBB5_40
kfm_LBB5_41:
        mov ecx, edi
        and ecx, -257
kfm_LBB5_42:
        cmp edi, 14
        je kfm_LBB5_71
        cmp edi, 15
        je kfm_LBB5_58
        cmp edi, 327
        je kfm_LBB5_70
        cmp edi, 337
        je kfm_LBB5_64
        cmp edi, 329
        je kfm_LBB5_56
        cmp edi, 335
        je kfm_LBB5_57
        cmp edi, 336
        je kfm_LBB5_63
        cmp edi, 328
        jne kfm_LBB5_59
        push -1
        jmp kfm_LBB5_65
kfm_LBB5_51:
        lea rbx, [kfm_L_str_51]
kfm_LBB5_52:
        mov qword[status], rbx
        jmp kfm_LBB5_68
kfm_LBB5_53:
        mov rdi, rbx
        xor esi, esi
kfm_LBB5_40:
        call mark_items
        jmp kfm_LBB5_68
kfm_LBB5_54:
        mov ecx, edi
        and ecx, -257
        cmp ecx, 55
        jne kfm_LBB5_42
        push 2
        jmp kfm_LBB5_38
kfm_LBB5_56:
        push -20
        jmp kfm_LBB5_65
kfm_LBB5_57:
        mov rdi, rbx
        mov esi, 1024
        jmp kfm_LBB5_67
kfm_LBB5_58:
        xor eax, 1
        mov dword[active], eax
        jmp kfm_LBB5_68
kfm_LBB5_59:
        cmp ecx, 82
        jne kfm_LBB5_72
        call current
        test rax, rax
        je kfm_LBB5_63
        cmp byte[rax + 14], 0
        jne kfm_LBB5_63
        xor byte[rax + 13], 1
kfm_LBB5_63:
        push 1
        jmp kfm_LBB5_65
kfm_LBB5_64:
        push 20
kfm_LBB5_65:
        pop rsi
        mov rdi, rbx
kfm_LBB5_67:
        call move_selection
kfm_LBB5_68:
        xor eax, eax
kfm_LBB5_69:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB5_70:
        mov rdi, rbx
        mov esi, -1024
        jmp kfm_LBB5_67
kfm_LBB5_71:
        mov rdi, rbx
        call go_parent
        jmp kfm_LBB5_68
kfm_LBB5_72:
        push 1
        pop rax
        cmp edi, 1
        je kfm_LBB5_69
        cmp edi, 28
        je kfm_LBB5_83
        cmp edi, 59
        je kfm_LBB5_92
        cmp edi, 339
        je kfm_LBB5_85
        cmp edi, 62
        je kfm_LBB5_88
        cmp edi, 63
        je kfm_LBB5_89
        cmp edi, 64
        je kfm_LBB5_86
        cmp edi, 65
        je kfm_LBB5_87
        cmp edi, 66
        je kfm_LBB5_85
        cmp edi, 88
        je kfm_LBB5_69
        cmp edi, 61
        jne kfm_LBB5_68
kfm_LBB5_83:
        xor edi, edi
        jmp kfm_LBB5_84
kfm_LBB5_85:
        push 6
        jmp kfm_LBB5_90
kfm_LBB5_86:
        push 5
        jmp kfm_LBB5_90
kfm_LBB5_87:
        mov byte[prompt], 0
        mov dword[dialog], 3
        jmp kfm_LBB5_68
kfm_LBB5_88:
        push 1
        pop rdi
kfm_LBB5_84:
        call open_item
        jmp kfm_LBB5_68
kfm_LBB5_89:
        push 4
kfm_LBB5_90:
        pop rdi
        call begin_action
        jmp kfm_LBB5_68
kfm_LBB5_92:
        mov dword[dialog], 1
        jmp kfm_LBB5_68
move_selection:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 128]
        test ecx, ecx
        je kfm_LBB6_3
        add esi, dword[rdi + 132]
        xor edx, edx
        test esi, esi
        cmovg edx, esi
        lea eax, [rcx - 1]
        cmp edx, ecx
        cmovb eax, edx
        mov dword[rdi + 132], eax
        mov ecx, dword[rdi + 136]
        cmp eax, ecx
        setae sil
        cmovb ecx, eax
        lea edx, [rcx + 20]
        cmp eax, edx
        setb r8b
        test sil, r8b
        jne kfm_LBB6_3
        lea esi, [rax - 19]
        cmp eax, edx
        cmovae ecx, esi
        mov dword[rdi + 136], ecx
kfm_LBB6_3:
        pop rbp
        ret
volume_path:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        cmp esi, 3
        ja kfm_LBB7_2
        lea rdx, [kfm_L_str]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add byte[r14], bl
        push 3
        jmp kfm_LBB7_5
kfm_LBB7_2:
        cmp ebx, 13
        ja kfm_LBB7_4
        lea rdx, [kfm_L_str_1]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add bl, byte[r14 + 4]
        add bl, -4
        mov byte[r14 + 4], bl
        push 6
        jmp kfm_LBB7_5
kfm_LBB7_4:
        add ebx, -14
        lea rdx, [kfm_L_str_2]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        mov eax, ebx
        shr eax, 2
        add byte[r14 + 3], al
        and bl, 3
        add byte[r14 + 5], bl
        push 7
kfm_LBB7_5:
        pop rax
        pop rbx
        pop r14
        pop rbp
        ret
load_pane:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12, rdi
        and qword[rdi + 152], 0
        and dword[rdi + 136], 0
        and qword[rdi + 128], 0
        push 4
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm_LBB8_12
        mov rbx, rax
        mov eax, dword[r12 + 148]
        cmp byte[r12 + rax], 0
        je kfm_LBB8_3
        mov eax, dword[r12 + 128]
        lea ecx, [rax + 1]
        mov dword[r12 + 128], ecx
        shl rax, 8
        lea rdi, [r12 + rax]
        add rdi, 188
        mov word[rdi - 16], 1
        mov byte[rdi - 14], 1
        lea rdx, [kfm_L_str_3]
        mov esi, 224
        call copy_text
kfm_LBB8_3:
        lea rax, [r12 + 160]
        mov qword[rbp - 72], rax
        lea r14, [read_buffer]
        push 13
        pop r15
        push 30
        pop r13
        mov qword[rbp - 56], rbx
        mov qword[rbp - 64], r12
kfm_LBB8_4:
        mov r8d, 4096
        mov rdi, r15
        mov rsi, r13
        mov rdx, rbx
        mov rcx, r14
        call native_call
        test rax, rax
        jle kfm_LBB8_13
        shr eax, 8
        xor ecx, ecx
        lea rbx, [read_buffer+32]
        mov qword[rbp - 80], rax
kfm_LBB8_6:
        cmp eax, ecx
        jbe kfm_LBB8_10
        mov r15d, dword[r12 + 128]
        cmp r15, 1024
        je kfm_LBB8_8
        lea eax, [r15 + 1]
        mov dword[r12 + 128], eax
        shl r15, 8
        mov rax, qword[rbx - 24]
        mov r13, r14
        mov r14, qword[rbp - 72]
        lea r12, [r14 + r15]
        add r12, 15
        mov qword[r12 - 15], rax
        mov eax, dword[rbx - 4]
        mov dword[r12 - 7], eax
        mov al, byte[rbx - 32]
        shr al, 4
        and al, 1
        mov byte[r12 - 3], al
        and word[r12 - 2], 0
        lea rsi, [rbx - 16]
        mov rdi, r12
        mov dword[rbp - 44], ecx
        call alias_name
        lea rdi, [r14 + r15]
        add rdi, 28
        mov r14, r13
        push 30
        pop r13
        push 13
        pop r15
        cmp byte[rbx], 0
        cmovne r12, rbx
        mov esi, 224
        mov rdx, r12
        mov r12, qword[rbp - 64]
        call copy_text
        mov ecx, dword[rbp - 44]
        mov rax, qword[rbp - 80]
        inc ecx
        add rbx, 256
        jmp kfm_LBB8_6
kfm_LBB8_10:
        cmp dword[r12 + 156], 0
        mov rbx, qword[rbp - 56]
        je kfm_LBB8_4
        jmp kfm_LBB8_11
kfm_LBB8_8:
        mov dword[r12 + 156], 1
        mov rbx, qword[rbp - 56]
kfm_LBB8_11:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r12
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp arrange
kfm_LBB8_12:
        mov dword[r12 + 152], 1
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB8_13:
        setne al
        movzx eax, al
        mov dword[r12 + 152], eax
        jmp kfm_LBB8_11
copy_text:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov esi, esi
        dec eax
        dec rsi
        xor ecx, ecx
kfm_LBB9_1:
        cmp esi, ecx
        je kfm_LBB9_2
        mov r8b, byte[rdx + rcx]
        test r8b, r8b
        je kfm_LBB9_5
        mov byte[rdi + rcx], r8b
        inc rcx
        jmp kfm_LBB9_1
kfm_LBB9_2:
        mov ecx, eax
        jmp kfm_LBB9_6
kfm_LBB9_5:
        mov eax, ecx
kfm_LBB9_6:
        mov byte[rdi + rcx], 0
        pop rbp
        ret
alias_name:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 8
        pop rax
kfm_LBB10_1:
        cmp rcx, 8
        je kfm_LBB10_4
        mov dl, byte[rsi + rcx]
        cmp dl, 32
        je kfm_LBB10_3
        mov byte[rdi + rcx], dl
        inc rcx
        jmp kfm_LBB10_1
kfm_LBB10_3:
        mov eax, ecx
kfm_LBB10_4:
        cmp byte[rsi + 8], 32
        je kfm_LBB10_10
        mov ecx, eax
        lea rdx, [rdi + rcx]
        inc rdx
        mov byte[rdx - 1], 46
        add eax, 4
        xor r8d, r8d
kfm_LBB10_6:
        cmp r8, 3
        je kfm_LBB10_10
        mov r9b, byte[rsi + r8 + 8]
        cmp r9b, 32
        je kfm_LBB10_9
        mov byte[rdx + r8], r9b
        inc r8
        jmp kfm_LBB10_6
kfm_LBB10_9:
        lea eax, [rcx + r8]
        inc eax
kfm_LBB10_10:
        mov eax, eax
        mov byte[rdi + rax], 0
        pop rbp
        ret
arrange:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 256
        mov rbx, rdi
        mov r14d, dword[rdi + 128]
        shr r14d, 1
kfm_LBB11_1:
        dec r14d
        cmp r14d, -1
        je kfm_LBB11_2
        mov edx, dword[rbx + 128]
        mov rdi, rbx
        mov esi, r14d
        call sift_down
        jmp kfm_LBB11_1
kfm_LBB11_2:
        mov r14d, dword[rbx + 128]
        lea r15, [rbx + 160]
        lea r12, [rbp - 288]
kfm_LBB11_3:
        cmp r14, 1
        jbe kfm_LBB11_6
        dec r14
        mov eax, r14d
        shl rax, 8
        add rax, r15
        mov ecx, 256
        mov rdi, r12
        mov rsi, r15
        rep movsb
        mov ecx, 256
        mov rdi, r15
        mov rsi, rax
        rep movsb
        mov ecx, 256
        mov rdi, rax
        mov rsi, r12
        rep movsb
        mov rdi, rbx
        xor esi, esi
        mov edx, r14d
        call sift_down
        jmp kfm_LBB11_3
kfm_LBB11_6:
        add rsp, 256
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sift_down:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov r12d, esi
        mov qword[rbp - 56], rdi
        lea r14, [rdi + 160]
        mov dword[rbp - 44], edx
kfm_LBB12_1:
        lea ebx, [2*r12 + 1]
        cmp ebx, edx
        jae kfm_LBB12_7
        lea r15d, [r12 + r12]
        add r15d, 2
        mov rax, qword[rbp - 56]
        mov r13d, dword[rax + 140]
        cmp r15d, edx
        jae kfm_LBB12_5
        mov edi, ebx
        shl rdi, 8
        add rdi, r14
        mov esi, r15d
        shl rsi, 8
        add rsi, r14
        mov edx, r13d
        call precedes
        test eax, eax
        je kfm_LBB12_5
        mov ebx, r15d
kfm_LBB12_5:
        mov r12d, r12d
        shl r12, 8
        add r12, r14
        mov r15d, ebx
        shl r15, 8
        add r15, r14
        mov rdi, r12
        mov rsi, r15
        mov edx, r13d
        call precedes
        test eax, eax
        mov edx, dword[rbp - 44]
        je kfm_LBB12_7
        mov ecx, 256
        lea rax, [rbp - 312]
        mov rdi, rax
        mov rsi, r12
        rep movsb
        mov ecx, 256
        mov rdi, r12
        mov rsi, r15
        rep movsb
        mov ecx, 256
        mov rdi, r15
        mov rsi, rax
        rep movsb
        mov r12d, ebx
        jmp kfm_LBB12_1
kfm_LBB12_7:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
precedes:
        mov al, byte[rsi + 14]
        cmp byte[rdi + 14], al
        jne kfm_LBB13_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov al, byte[rdi + 12]
        cmp al, byte[rsi + 12]
        jne kfm_LBB13_7
        cmp edx, 1
        je kfm_LBB13_11
        cmp edx, 3
        je kfm_LBB13_9
        cmp edx, 2
        jne kfm_LBB13_12
        mov rax, qword[rbx]
        cmp qword[r14], rax
        jne kfm_LBB13_10
        jmp kfm_LBB13_12
kfm_LBB13_6:
        seta al
        movzx eax, al
        ret
kfm_LBB13_7:
        seta al
kfm_LBB13_8:
        movzx eax, al
        jmp kfm_LBB13_14
kfm_LBB13_9:
        mov eax, dword[rbx + 8]
        cmp dword[r14 + 8], eax
        je kfm_LBB13_12
kfm_LBB13_10:
        setb al
        jmp kfm_LBB13_8
kfm_LBB13_11:
        test al, al
        je kfm_LBB13_15
kfm_LBB13_12:
        add r14, 28
        add rbx, 28
        mov rdi, r14
        mov rsi, rbx
        call compare_text
kfm_LBB13_13:
        shr eax, 31
kfm_LBB13_14:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB13_15:
        lea rdi, [r14 + 28]
        call extension
        mov r15, rax
        lea rdi, [rbx + 28]
        call extension
        mov rdi, r15
        mov rsi, rax
        call compare_text
        test eax, eax
        je kfm_LBB13_12
        jmp kfm_LBB13_13
compare_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm_LBB14_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je kfm_LBB14_2
        lea r8d, [rdx - 65]
        lea r10d, [rdx + 32]
        cmp r8b, 26
        cmovae r10d, edx
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        cmp r8b, 26
        mov r11d, ecx
        cmovb r11d, r9d
        cmp r10d, r11d
        jne kfm_LBB14_3
        inc rax
        jmp kfm_LBB14_1
kfm_LBB14_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
kfm_LBB14_3:
        lea esi, [rdx - 65]
        lea eax, [rdx + 32]
        cmp sil, 26
        cmovae eax, edx
        cmp r8b, 26
        cmovb ecx, r9d
        sub eax, ecx
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kfm_LBB15_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je kfm_LBB15_4
        test edx, edx
        je kfm_LBB15_3
        jmp kfm_LBB15_5
kfm_LBB15_4:
        lea rcx, [rax + 1]
kfm_LBB15_5:
        inc rax
        jmp kfm_LBB15_1
kfm_LBB15_3:
        test rcx, rcx
        cmovne rax, rcx
        pop rbp
        ret
paint_pane:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov eax, edi
        imul r12, rax, 262304
        lea r14, [panes]
        lea r15, [r14 + r12]
        test edi, edi
        push 4
        pop rax
        mov r13d, 404
        cmove r13d, eax
        mov dword[rbp - 44], edi
        cmp edi, dword[active]
        mov eax, 3561074
        mov r8d, 2505548
        cmove r8d, eax
        push 7
        pop rsi
        push 25
        pop rcx
        mov edi, r13d
        mov edx, 392
        call kfm_box
        lea rbx, [rbp - 304]
        push 46
        pop rdx
        mov rdi, rbx
        mov rsi, r15
        call clipped
        lea edi, [r13 + 8]
        push 12
        pop rsi
        mov edx, 11397364
        mov rcx, rbx
        call kfm_text
        push 34
        pop rbx
        push 16
        pop rcx
        mov edi, r13d
        mov esi, ebx
        mov edx, 392
        mov r8d, 2505548
        call kfm_box
        lea edi, [r13 + 24]
        mov eax, dword[r12 + r14 + 140]
        lea rdx, [sorts.rel]
        movsxd rcx, dword[rdx + 4*rax]
        add rcx, rdx
        mov dword[rbp - 56], edi
        mov esi, ebx
        mov edx, 11320525
        call kfm_text
        lea edi, [r13 + 286]
        lea rcx, [kfm_L_str_4]
        mov dword[rbp - 52], edi
        mov esi, ebx
        mov edx, 11320525
        call kfm_text
        mov rcx, r14
        mov r14d, dword[r12 + r14 + 136]
        mov qword[rbp - 64], r13
        lea eax, [r13 + 7]
        mov dword[rbp - 48], eax
        mov rax, r14
        shl rax, 8
        add rax, r12
        lea rbx, [rax + rcx]
        add rbx, 188
        imul r12d, r14d, 17
        add r12d, 52
        mov qword[rbp - 72], r15
kfm_LBB16_1:
        mov eax, dword[r15 + 128]
        cmp r14, rax
        jae kfm_LBB16_3
        mov eax, dword[r15 + 136]
        lea ecx, [rax + 20]
        cmp r14, rcx
        jae kfm_LBB16_3
        imul r13d, eax, -17
        add r13d, r12d
        mov eax, dword[r15 + 132]
        cmp r14, rax
        jne kfm_LBB16_7
        mov eax, dword[rbp - 44]
        cmp eax, dword[active]
        mov r8d, 2505548
        mov eax, 3561074
        cmove r8d, eax
        mov rdi, qword[rbp - 64]
        mov esi, r13d
        mov edx, 392
        push 17
        pop rcx
        call kfm_box
kfm_LBB16_7:
        cmp byte[rbx - 15], 0
        je kfm_LBB16_9
        mov edi, dword[rbp - 48]
        mov esi, r13d
        mov edx, 16766604
        lea rcx, [kfm_L_str_5]
        call kfm_text
kfm_LBB16_9:
        lea r15, [rbp - 304]
        mov rdi, r15
        mov rsi, rbx
        push 31
        pop rdx
        call clipped
        mov edx, 16766604
        cmp byte[rbx - 15], 0
        jne kfm_LBB16_11
        cmp byte[rbx - 16], 0
        mov edx, 11397364
        mov eax, 15330802
        cmove edx, eax
kfm_LBB16_11:
        mov edi, dword[rbp - 56]
        mov esi, r13d
        mov rcx, r15
        call kfm_text
        cmp byte[rbx - 16], 0
        lea rcx, [kfm_L_str_6]
        jne kfm_LBB16_13
        mov rsi, qword[rbx - 28]
        mov rdi, r15
        call decimal
        mov rcx, r15
kfm_LBB16_13:
        mov edi, dword[rbp - 52]
        mov esi, r13d
        mov edx, 11320525
        call kfm_text
        inc r14
        add rbx, 256
        add r12d, 17
        mov r15, qword[rbp - 72]
        jmp kfm_LBB16_1
kfm_LBB16_3:
        cmp dword[r15 + 152], 0
        je kfm_LBB16_14
        lea rcx, [kfm_L_str_7]
        jmp kfm_LBB16_16
kfm_LBB16_14:
        cmp dword[r15 + 156], 0
        je kfm_LBB16_17
        lea rcx, [kfm_L_str_8]
kfm_LBB16_16:
        mov rdi, qword[rbp - 64]
        or edi, 10
        mov esi, 390
        mov edx, 16766604
        call kfm_text
kfm_LBB16_17:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clipped:
        push rbp
        mov rbp, rsp
        mov cl, byte[rsi]
        xor eax, eax
kfm_LBB17_2:
        test cl, cl
        je kfm_LBB17_6
        test edx, edx
        je kfm_LBB17_6
        mov r8d, ecx
kfm_LBB17_5:
        mov r9d, eax
        mov byte[rdi + r9], r8b
        inc eax
        mov r8b, byte[rsi + 1]
        inc rsi
        cmp r8b, -64
        jl kfm_LBB17_5
        xor r9d, r9d
        cmp cl, -64
        setge r9b
        sub edx, r9d
        mov ecx, r8d
        jmp kfm_LBB17_2
kfm_LBB17_6:
        mov eax, eax
        mov byte[rdi + rax], 0
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 10
        pop r8
kfm_LBB18_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rdi + r9], dl
        cmp rsi, 9
        mov rsi, rax
        ja kfm_LBB18_1
        mov eax, ecx
        shr eax, 1
        lea edx, [rcx - 1]
        xor esi, esi
kfm_LBB18_3:
        cmp rax, rsi
        je kfm_LBB18_4
        mov r8b, byte[rdi + rsi]
        mov r9d, edx
        mov r10b, byte[rdi + r9]
        mov byte[rdi + rsi], r10b
        mov byte[rdi + r9], r8b
        inc rsi
        dec edx
        jmp kfm_LBB18_3
kfm_LBB18_4:
        mov eax, ecx
        mov byte[rdi + rax], 0
        pop rbp
        ret
optical_drive:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, 46
        jb kfm_LBB19_2
        add edi, -46
        mov ebx, edi
        jmp kfm_LBB19_5
kfm_LBB19_2:
        push -1
        pop rbx
        cmp edi, 3
        ja kfm_LBB19_5
        mov edx, edi
        push 12
        pop rdi
        mov esi, 843337046
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 5
        ja kfm_LBB19_5
        mov ecx, dword[optical_drives]
        bt ecx, eax
        cmovb ebx, eax
kfm_LBB19_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
dialog_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        cmp edi, 1
        sete al
        mov r12d, dword[dialog]
        cmp r12d, 1
        sete cl
        or cl, al
        jne kfm_LBB20_2
        mov ebx, edi
        mov eax, r12d
        xor eax, 7
        mov ecx, edi
        xor ecx, 28
        or ecx, eax
        jne kfm_LBB20_4
kfm_LBB20_2:
        and dword[dialog], 0
kfm_LBB20_3:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB20_4:
        cmp r12d, 7
        je kfm_LBB20_3
        mov r14d, esi
        cmp r12d, 2
        jne kfm_LBB20_23
        cmp ebx, 336
        je kfm_LBB20_8
        cmp ebx, 328
        jne kfm_LBB20_12
kfm_LBB20_8:
        xor eax, eax
        cmp ebx, 336
        sete al
        lea eax, [2*rax - 1]
        mov ecx, dword[volume_choice]
        push 53
        pop rdx
        mov rsi, qword[disk_choices]
        push 51
        pop rdi
        xor r8d, r8d
kfm_LBB20_9:
        dec edx
        je kfm_LBB20_11
        add ecx, eax
        cmovs ecx, edi
        cmp ecx, 52
        cmovge ecx, r8d
        mov dword[volume_choice], ecx
        bt rsi, rcx
        jae kfm_LBB20_9
kfm_LBB20_11:
        call reveal_disk
kfm_LBB20_12:
        mov eax, r14d
        and eax, 252
        cmp eax, 48
        jne kfm_LBB20_15
        mov rax, qword[volume_mask]
        add r14d, -48
        bt rax, r14
        jae kfm_LBB20_15
        mov dword[volume_choice], r14d
        call reveal_disk
kfm_LBB20_15:
        cmp ebx, 28
        jne kfm_LBB20_37
        mov rax, qword[disk_choices]
        mov r14d, dword[volume_choice]
        bt rax, r14
        jae kfm_LBB20_3
        cmp r14d, 46
        jb kfm_LBB20_35
        push 2
        pop r12
        mov edi, r14d
        call optical_drive
        mov r15d, eax
        call refresh_disk_choices
        xor r14d, r14d
        lea r13, [kfm_L_str_44]
kfm_LBB20_19:
        cmp r14, 4
        je kfm_LBB20_36
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm_LBB20_22
        mov edi, r14d
        call optical_drive
        cmp eax, r15d
        je kfm_LBB20_35
kfm_LBB20_22:
        inc r14
        jmp kfm_LBB20_19
kfm_LBB20_23:
        cmp r12d, 3
        setne al
        cmp ebx, 28
        sete cl
        or cl, al
        jne kfm_LBB20_28
        xor ecx, ecx
        lea rax, [prompt]
kfm_LBB20_25:
        mov edx, ecx
        inc ecx
        cmp byte[rdx + rax], 0
        jne kfm_LBB20_25
        cmp ebx, 14
        setne sil
        cmp ecx, 1
        sete dil
        or dil, sil
        jne kfm_LBB20_32
        add ecx, -2
        jmp kfm_LBB20_34
kfm_LBB20_28:
        cmp ebx, 28
        jne kfm_LBB20_3
        and dword[dialog], 0
        mov r14d, dword[active]
        imul rbx, r14, 262304
        lea r15, [panes]
        add rbx, r15
        cmp r12d, 3
        jne kfm_LBB20_43
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm_LBB20_61
        mov rcx, qword[media_generation]
        lea rsi, [dest_path]
        push 1
        pop rdi
        xor edx, edx
        call kfm_mutate
        test rax, rax
        lea rcx, [kfm_L_str_43]
        lea rax, [kfm_L_str_42]
        cmove rax, rcx
        jmp kfm_LBB20_62
kfm_LBB20_32:
        lea esi, [r14 - 32]
        cmp esi, 95
        setae sil
        cmp r14d, 47
        sete dil
        cmp ecx, 127
        seta r8b
        or dil, sil
        or dil, r8b
        jne kfm_LBB20_3
        mov byte[rdx + rax], r14b
        mov ecx, ecx
kfm_LBB20_34:
        mov byte[rcx + rax], 0
        jmp kfm_LBB20_3
kfm_LBB20_35:
        mov eax, dword[dialog_pane]
        imul rax, rax, 262304
        lea rdi, [panes]
        add rdi, rax
        mov esi, r14d
        call set_volume
        mov eax, dword[dialog_pane]
        mov dword[active], eax
        xor r13d, r13d
        xor r12d, r12d
kfm_LBB20_36:
        mov qword[status], r13
        mov dword[dialog], r12d
kfm_LBB20_37:
        cmp ebx, 339
        je kfm_LBB20_40
        cmp ebx, 338
        jne kfm_LBB20_3
        push 2
        jmp kfm_LBB20_41
kfm_LBB20_40:
        push 1
kfm_LBB20_41:
        pop rdi
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp change_tray
kfm_LBB20_43:
        mov rdi, rbx
        call marked_count
        mov edx, dword[rbx + 128]
        test edx, edx
        je kfm_LBB20_3
        mov dword[rbp - 44], eax
        xor r14, 1
        imul rcx, r14, 262304
        add r15, rcx
        mov qword[rbp - 56], r15
        xor eax, eax
        cmp r12d, 4
        sete al
        add eax, 3
        mov dword[rbp - 48], eax
        lea r13, [rbx + 160]
        xor r15d, r15d
        xor r14d, r14d
kfm_LBB20_45:
        mov ecx, edx
        cmp r15, rcx
        jae kfm_LBB20_58
        cmp byte[r13 + 14], 0
        jne kfm_LBB20_57
        cmp dword[rbp - 44], 0
        je kfm_LBB20_49
        cmp byte[r13 + 13], 0
        jne kfm_LBB20_50
        jmp kfm_LBB20_57
kfm_LBB20_49:
        mov ecx, dword[rbx + 132]
        cmp r15, rcx
        jne kfm_LBB20_57
kfm_LBB20_50:
        lea rdi, [source_path]
        mov rsi, rbx
        mov rdx, r13
        call item_path
        test eax, eax
        je kfm_LBB20_58
        cmp r12d, 6
        jne kfm_LBB20_53
        xor eax, eax
        cmp byte[r13 + 12], 0
        setne al
        lea edi, [8*rax + 2]
        mov rcx, qword[media_generation]
        lea rsi, [source_path]
        xor edx, edx
        jmp kfm_LBB20_55
kfm_LBB20_53:
        lea rdi, [dest_path]
        mov rsi, qword[rbp - 56]
        mov rdx, r13
        call item_path
        test eax, eax
        je kfm_LBB20_58
        mov rcx, qword[media_generation]
        mov edi, dword[rbp - 48]
        lea rsi, [source_path]
        lea rdx, [dest_path]
kfm_LBB20_55:
        call kfm_mutate
        test rax, rax
        jne kfm_LBB20_58
        inc r14d
        mov edx, dword[rbx + 128]
kfm_LBB20_57:
        inc r15
        add r13, 256
        jmp kfm_LBB20_45
kfm_LBB20_58:
        mov edx, dword[rbp - 44]
        test edx, edx
        jne kfm_LBB20_60
        mov eax, dword[rbx + 132]
        shl rax, 8
        xor edx, edx
        cmp byte[rbx + rax + 174], 0
        sete dl
kfm_LBB20_60:
        test r14d, r14d
        lea rax, [kfm_L_str_50]
        lea rcx, [kfm_L_str_49]
        cmove rcx, rax
        cmp r14d, edx
        lea rax, [kfm_L_str_48]
        cmovne rax, rcx
        mov qword[status], rax
        mov rdi, rbx
        call load_pane
        mov rdi, qword[rbp - 56]
        jmp kfm_LBB20_63
kfm_LBB20_61:
        lea rax, [kfm_L_str_42]
kfm_LBB20_62:
        mov qword[status], rax
        mov rdi, rbx
kfm_LBB20_63:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
choose_disk:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call refresh_disk_choices
        mov dword[dialog], 2
        mov dword[dialog_pane], ebx
        mov eax, ebx
        imul rax, rax, 262304
        lea rcx, [panes]
        mov eax, dword[rax + rcx + 144]
        mov dword[volume_choice], eax
        and dword[volume_scroll], 0
        add rsp, 8
        pop rbx
        pop rbp
        jmp reveal_disk
mark_items:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 128]
        add rdi, 174
        xor ecx, ecx
kfm_LBB22_1:
        cmp rcx, rax
        jae kfm_LBB22_7
        cmp byte[rdi], 0
        jne kfm_LBB22_6
        mov edx, esi
        cmp esi, 2
        jne kfm_LBB22_5
        xor edx, edx
        cmp byte[rdi - 1], 0
        sete dl
kfm_LBB22_5:
        mov byte[rdi - 1], dl
kfm_LBB22_6:
        inc rcx
        add rdi, 256
        jmp kfm_LBB22_1
kfm_LBB22_7:
        pop rbp
        ret
go_parent:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 148]
        cmp byte[rdi + rax], 0
        je kfm_LBB23_8
        xor ecx, ecx
kfm_LBB23_2:
        mov edx, ecx
        inc ecx
        cmp byte[rdi + rdx], 0
        jne kfm_LBB23_2
        lea esi, [rcx - 1]
        cmp eax, esi
        cmovb esi, eax
kfm_LBB23_4:
        mov r8, rdx
        cmp rdx, rax
        jbe kfm_LBB23_5
        lea rdx, [r8 - 1]
        dec ecx
        cmp byte[rdi + r8 - 1], 47
        jne kfm_LBB23_4
        jmp kfm_LBB23_7
kfm_LBB23_8:
        pop rbp
        ret
kfm_LBB23_5:
        mov ecx, esi
kfm_LBB23_7:
        cmp rax, r8
        sbb ecx, 0
        mov byte[rdi + rcx], 0
        pop rbp
        jmp load_pane
current:
        push rbp
        mov rbp, rsp
        mov eax, dword[active]
        imul rcx, rax, 262304
        lea rax, [panes]
        cmp dword[rcx + rax + 128], 0
        je kfm_LBB24_1
        add rax, rcx
        mov ecx, dword[rax + 132]
        shl rcx, 8
        add rax, rcx
        add rax, 160
        jmp kfm_LBB24_3
kfm_LBB24_1:
        xor eax, eax
kfm_LBB24_3:
        pop rbp
        ret
open_item:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        call current
        test rax, rax
        je kfm_LBB25_10
        mov r15, rax
        mov eax, dword[active]
        imul rax, rax, 262304
        lea r14, [panes]
        add r14, rax
        cmp byte[r15 + 14], 0
        je kfm_LBB25_2
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp go_parent
kfm_LBB25_2:
        lea rdi, [source_path]
        mov rsi, r14
        mov rdx, r15
        call item_path
        test eax, eax
        je kfm_LBB25_3
        cmp byte[r15 + 12], 0
        je kfm_LBB25_5
        lea rdx, [source_path]
        mov rdi, r14
        mov esi, 128
        call copy_text
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfm_LBB25_3:
        lea rax, [kfm_L_str_51]
kfm_LBB25_9:
        mov qword[status], rax
        jmp kfm_LBB25_10
kfm_LBB25_5:
        test ebx, ebx
        jne kfm_LBB25_7
        lea rdi, [source_path]
        call kfm_open
        test rax, rax
        jns kfm_LBB25_10
kfm_LBB25_7:
        lea rdx, [kfm_L_str_54]
        lea rcx, [source_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm_LBB25_8
kfm_LBB25_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB25_8:
        lea rax, [kfm_L_str_55]
        jmp kfm_LBB25_9
begin_action:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, 3
        jne kfm_LBB26_2
        mov byte[prompt], 0
        push 3
        pop rbx
        jmp kfm_LBB26_5
kfm_LBB26_2:
        mov ebx, edi
        call current
        test rax, rax
        je kfm_LBB26_4
        cmp byte[rax + 14], 0
        je kfm_LBB26_5
kfm_LBB26_4:
        mov eax, dword[active]
        imul rax, rax, 262304
        lea rdi, [panes]
        add rdi, rax
        call marked_count
        test eax, eax
        je kfm_LBB26_6
kfm_LBB26_5:
        mov dword[dialog], ebx
kfm_LBB26_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
reveal_disk:
        push rbp
        mov rbp, rsp
        mov ecx, dword[volume_choice]
        mov rdx, qword[disk_choices]
        xor esi, esi
        xor eax, eax
kfm_LBB27_1:
        cmp rcx, rsi
        je kfm_LBB27_2
        bt rdx, rsi
        adc eax, 0
        inc rsi
        jmp kfm_LBB27_1
kfm_LBB27_2:
        mov ecx, dword[volume_scroll]
        cmp eax, ecx
        jb kfm_LBB27_5
        add ecx, 5
        cmp eax, ecx
        jb kfm_LBB27_6
        add eax, -4
kfm_LBB27_5:
        mov dword[volume_scroll], eax
kfm_LBB27_6:
        pop rbp
        ret
change_tray:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js kfm_LBB28_5
        mov edx, ebx
        mov ecx, eax
        push 13
        pop rdi
        push 75
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je kfm_LBB28_3
        lea rax, [kfm_L_str_47]
        jmp kfm_LBB28_4
kfm_LBB28_3:
        call refresh_disk_choices
        mov dword[dialog], 2
        cmp ebx, 2
        lea rcx, [kfm_L_str_45]
        lea rax, [kfm_L_str_46]
        cmove rax, rcx
kfm_LBB28_4:
        mov qword[status], rax
kfm_LBB28_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
child_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov rdx, rsi
        mov r15, rdi
        mov esi, 128
        call copy_text
        lea ecx, [rax - 127]
        xor r14d, r14d
        cmp ecx, -126
        jb kfm_LBB29_5
        mov ecx, eax
        cmp byte[r15 + rcx - 1], 47
        je kfm_LBB29_3
        inc eax
        mov byte[r15 + rcx], 47
        mov rcx, rax
kfm_LBB29_3:
        add r15, rcx
        mov esi, 128
        sub esi, eax
        mov rdi, r15
        mov rdx, rbx
        call copy_text
        test eax, eax
        je kfm_LBB29_5
        mov eax, eax
        xor r14d, r14d
        cmp byte[rbx + rax], 0
        sete r14b
kfm_LBB29_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
refresh_disk_choices:
        push rbp
        mov rbp, rsp
        push 12
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call update_media
        push 13
        pop rdi
        push 75
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[optical_drives], eax
        shl rax, 46
        or rax, qword[volume_mask]
        mov qword[disk_choices], rax
        pop rbp
        ret
marked_count:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 128]
        shl rcx, 8
        xor edx, edx
        xor eax, eax
kfm_LBB31_1:
        cmp rcx, rdx
        je kfm_LBB31_2
        movzx esi, byte[rdi + rdx + 173]
        add eax, esi
        add rdx, 256
        jmp kfm_LBB31_1
kfm_LBB31_2:
        pop rbp
        ret
item_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        add rdx, 28
        call child_path
        test eax, eax
        je kfm_LBB32_2
        push 1
        pop rax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB32_2:
        add rbx, 15
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp child_path
        align 16
kfm_LCPI33_0:
        db 8 dup 0
        dq 1
count_directory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 424
        mov dword[rbp - 44], esi
        cmp esi, 8
        je kfm_LBB33_1
        mov r14, rdi
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm_LBB33_1
        mov r15, rax
        inc dword[rbp - 44]
        push 30
        pop r13
        lea r12, [rbp - 328]
        lea rbx, [rbp - 464]
        mov qword[rbp - 56], rax
kfm_LBB33_4:
        mov r8d, 256
        push 13
        pop rdi
        mov rsi, r13
        mov rdx, r15
        mov rcx, r12
        call native_call
        cmp rax, 256
        jne kfm_LBB33_5
        test byte[rbp - 328], 16
        jne kfm_LBB33_11
        movaps xmm0, dqword[kfm_LCPI33_0]
        movlps xmm0, qword[rbp - 320]
        paddq xmm0, dqword[totals]
        movdqa dqword[totals], xmm0
        jmp kfm_LBB33_4
kfm_LBB33_11:
        inc qword[totals+16]
        cmp byte[rbp - 296], 0
        je kfm_LBB33_14
        mov rdi, rbx
        mov rsi, r14
        lea rdx, [rbp - 296]
        call child_path
        test eax, eax
        je kfm_LBB33_14
        mov rdi, rbx
        mov esi, dword[rbp - 44]
        call count_directory
        jmp kfm_LBB33_4
kfm_LBB33_14:
        mov r12, r13
        lea r13, [rbp - 69]
        mov rdi, r13
        lea rsi, [rbp - 312]
        call alias_name
        mov rdi, rbx
        mov r15, r14
        mov rsi, r14
        mov rdx, r13
        call child_path
        test eax, eax
        je kfm_LBB33_16
        mov rdi, rbx
        mov esi, dword[rbp - 44]
        call count_directory
        jmp kfm_LBB33_17
kfm_LBB33_16:
        mov dword[totals+24], 1
kfm_LBB33_17:
        mov r13, r12
        lea r12, [rbp - 328]
        mov r14, r15
        mov r15, qword[rbp - 56]
        jmp kfm_LBB33_4
kfm_LBB33_1:
        mov dword[totals+24], 1
        jmp kfm_LBB33_8
kfm_LBB33_5:
        test rax, rax
        je kfm_LBB33_7
        mov dword[totals+24], 1
kfm_LBB33_7:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm_LBB33_8:
        add rsp, 424
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_L_str:
        db 48,58,47,0
kfm_L_str_1:
        db 47,116,109,112,48,47,0
kfm_L_str_2:
        db 47,118,100,48,47,49,47,0
kfm_L_str_3:
        db 46,46,0
        align 4
commands.rel:
        dd kfm_L_str_13-commands.rel
        dd kfm_L_str_14-commands.rel
        dd kfm_L_str_15-commands.rel
        dd kfm_L_str_16-commands.rel
        dd kfm_L_str_17-commands.rel
        dd kfm_L_str_18-commands.rel
        dd kfm_L_str_19-commands.rel
        dd kfm_L_str_20-commands.rel
        align 4
sorts.rel:
        dd kfm_L_str_9-sorts.rel
        dd kfm_L_str_10-sorts.rel
        dd kfm_L_str_11-sorts.rel
        dd kfm_L_str_12-sorts.rel
kfm_L_str_4:
        db 66,121,116,101,115,0
kfm_L_str_5:
        db 42,0
kfm_L_str_6:
        db 60,68,73,82,62,0
kfm_L_str_7:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
kfm_L_str_8:
        db 83,104,111,119,105,110,103,32,116,104,101,32,102,105,114,115,116,32,49,48,50,52,32,101,110,116,114,105,101,115,46,0
kfm_L_str_9:
        db 78,97,109,101,0
kfm_L_str_10:
        db 84,121,112,101,0
kfm_L_str_11:
        db 83,105,122,101,0
kfm_L_str_12:
        db 68,97,116,101,0
kfm_L_str_13:
        db 70,49,32,72,101,108,112,0
kfm_L_str_14:
        db 70,51,32,86,105,101,119,0
kfm_L_str_15:
        db 70,52,32,69,100,105,116,0
kfm_L_str_16:
        db 70,53,32,67,111,112,121,0
kfm_L_str_17:
        db 70,54,32,77,111,118,101,0
kfm_L_str_18:
        db 70,55,32,77,107,100,105,114,0
kfm_L_str_19:
        db 70,56,32,68,101,108,101,116,101,0
kfm_L_str_20:
        db 70,49,50,32,69,120,105,116,0
        align 4
help.rel:
        dd kfm_L_str_31-help.rel
        dd kfm_L_str_32-help.rel
        dd kfm_L_str_33-help.rel
        dd kfm_L_str_34-help.rel
        dd kfm_L_str_35-help.rel
        dd kfm_L_str_36-help.rel
        dd kfm_L_str_37-help.rel
kfm_L_str_21:
        db 82,105,103,104,116,32,118,111,108,117,109,101,0
kfm_L_str_22:
        db 76,101,102,116,32,118,111,108,117,109,101,0
kfm_L_str_23:
        db 79,112,116,105,99,97,108,32,100,114,105,118,101,32,48,0
kfm_L_str_24:
        db 73,110,115,32,108,111,97,100,115,32,116,104,101,32,116,114,97,121,46,32,68,101,108,32,101,106,101,99,116,115,46,0
kfm_L_str_25:
        db 67,114,101,97,116,101,32,102,111,108,100,101,114,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm_L_str_26:
        db 69,110,116,101,114,32,99,114,101,97,116,101,115,32,116,104,101,32,102,111,108,100,101,114,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm_L_str_27:
        db 67,111,112,121,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm_L_str_28:
        db 77,111,118,101,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm_L_str_29:
        db 68,101,108,101,116,101,32,116,104,101,32,115,101,108,101,99,116,101,100,32,101,110,116,114,105,101,115,63,0
kfm_L_str_30:
        db 69,110,116,101,114,32,99,111,110,102,105,114,109,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm_L_str_31:
        db 84,97,98,32,115,101,108,101,99,116,115,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,46,32,69,110,116,101,114,32,111,112,101,110,115,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfm_L_str_32:
        db 65,108,116,43,70,49,32,97,110,100,32,65,108,116,43,70,50,32,115,101,108,101,99,116,32,116,104,101,32,108,101,102,116,32,97,110,100,32,114,105,103,104,116,32,118,111,108,117,109,101,46,0
kfm_L_str_33:
        db 67,116,114,108,43,70,51,32,116,104,114,111,117,103,104,32,67,116,114,108,43,70,54,32,115,111,114,116,32,98,121,32,110,97,109,101,44,32,116,121,112,101,44,32,115,105,122,101,32,97,110,100,32,100,97,116,101,46,0
kfm_L_str_34:
        db 73,110,115,101,114,116,32,109,97,114,107,115,32,111,110,101,32,105,116,101,109,46,32,67,116,114,108,43,65,32,109,97,114,107,115,32,97,108,108,46,32,75,101,121,112,97,100,32,45,32,99,108,101,97,114,115,32,109,97,114,107,115,46,0
kfm_L_str_35:
        db 70,53,32,97,110,100,32,70,54,32,99,111,112,121,32,111,114,32,109,111,118,101,32,116,104,101,32,109,97,114,107,101,100,32,105,116,101,109,115,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,46,0
kfm_L_str_36:
        db 65,108,116,43,69,110,116,101,114,32,115,104,111,119,115,32,116,111,116,97,108,115,46,32,83,104,105,102,116,43,87,32,116,105,108,101,115,44,32,67,116,114,108,43,87,32,115,116,114,101,116,99,104,101,115,32,119,97,108,108,112,97,112,101,114,46,0
kfm_L_str_37:
        db 69,115,99,32,114,101,116,117,114,110,115,32,116,111,32,116,104,101,32,112,97,110,101,115,46,0
kfm_L_str_38:
        db 70,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
kfm_L_str_39:
        db 70,105,108,101,115,0
kfm_L_str_40:
        db 70,111,108,100,101,114,115,0
kfm_L_str_41:
        db 83,111,109,101,32,101,110,116,114,105,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,99,111,117,110,116,101,100,46,0
kfm_L_str_42:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,111,108,100,101,114,46,0
kfm_L_str_43:
        db 70,111,108,100,101,114,32,99,114,101,97,116,101,100,46,0
kfm_L_str_44:
        db 78,111,32,114,101,97,100,97,98,108,101,32,100,105,115,99,32,105,110,32,116,104,105,115,32,100,114,105,118,101,46,0
kfm_L_str_45:
        db 84,114,97,121,32,99,108,111,115,101,100,46,0
kfm_L_str_46:
        db 68,105,115,99,32,101,106,101,99,116,101,100,46,0
kfm_L_str_47:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,114,97,116,101,32,116,104,101,32,111,112,116,105,99,97,108,32,116,114,97,121,46,0
kfm_L_str_48:
        db 68,111,110,101,46,0
kfm_L_str_49:
        db 83,111,109,101,32,101,110,116,114,105,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,99,104,97,110,103,101,100,46,0
kfm_L_str_50:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
kfm_L_str_51:
        db 70,105,108,101,32,112,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
kfm_L_str_52:
        db 47,80,82,79,71,82,65,77,83,47,75,73,86,46,66,73,78,0
kfm_L_str_53:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,105,109,97,103,101,32,102,111,114,32,119,97,108,108,112,97,112,101,114,46,0
kfm_L_str_54:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
kfm_L_str_55:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
        align 16
on_click.keys:
        dd 59
        dd 61
        dd 62
        dd 63
        dd 64
        dd 65
        dd 66
        dd 88
virtual at kfm_bss
        align 8
media_generation:
        rb 8
        align 8
volume_mask:
        rb 8
        align 16
panes:
        rb 524608
        align 8
last_click:
        rb 8
        align 4
dialog:
        rb 4
        align 4
active:
        rb 4
        align 16
read_buffer:
        rb 4096
        align 8
status:
        rb 8
        align 4
dialog_pane:
        rb 4
        align 8
disk_choices:
        rb 8
        align 4
volume_scroll:
        rb 4
        align 4
volume_choice:
        rb 4
        align 16
prompt:
        rb 128
        align 4
optical_drives:
        rb 4
        align 16
info_path:
        rb 128
        align 16
totals:
        rb 32
        align 16
dest_path:
        rb 128
        align 16
source_path:
        rb 128
        align 4
clicked_pane:
        rb 4
        align 4
clicked_row:
        rb 4
end virtual
