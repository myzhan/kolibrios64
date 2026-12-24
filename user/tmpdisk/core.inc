; Generated native x86-64 assembly.
TileX:
        push rbp
        mov rbp, rsp
        mov eax, edi
        push 3
        pop rcx
        cdq
        idiv ecx
        imul eax, eax, 150
        add eax, 24
        pop rbp
        ret
TileY:
        push rbp
        mov rbp, rsp
        mov eax, edi
        push 3
        pop rcx
        cdq
        idiv ecx
        imul eax, edx, 63
        add eax, 43
        pop rbp
        ret
GetDisks:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        pop rbp
        jmp disk_call
GetDiskSizeInMb:
        push rbp
        mov rbp, rsp
        mov esi, edi
        push 1
        pop rdi
        xor edx, edx
        call disk_call
        mov edi, eax
        pop rbp
        jmp itoa
itoa:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [itoa.buf+10]
        push 10
        pop r8
cmm_LBB4_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB4_1
        test edi, edi
        js cmm_LBB4_4
        inc rcx
        jmp cmm_LBB4_5
cmm_LBB4_4:
        mov byte[rcx], 45
cmm_LBB4_5:
        mov rax, rcx
        pop rbp
        ret
DrawGrid:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        and dword[disk_num], 0
        xor ecx, ecx
        lea r9, [disk_list]
        xor edx, edx
cmm_LBB5_1:
        movsxd rax, ecx
        cmp edx, 10
        je cmm_LBB5_2
        bt edi, edx
        jae cmm_LBB5_6
        lea ecx, [rax + 1]
        mov dword[disk_num], ecx
        mov dword[r9 + 4*rax], edx
cmm_LBB5_6:
        inc edx
        jmp cmm_LBB5_1
cmm_LBB5_2:
        test ecx, ecx
        je cmm_LBB5_3
        cmp dword[mode], 0
        jne cmm_LBB5_13
        mov edx, dword[selected]
        bt edi, edx
        jb cmm_LBB5_13
        push 1
        pop rsi
        mov r8, r9
cmm_LBB5_10:
        mov rdi, r8
        cmp rsi, rax
        jge cmm_LBB5_12
        lea r8, [rdi + 4]
        inc rsi
        cmp dword[rdi], edx
        jl cmm_LBB5_10
cmm_LBB5_12:
        mov eax, dword[rdi]
        mov dword[selected], eax
cmm_LBB5_13:
        push -53
        pop rax
        mov dword[rbp - 44], eax
        push 53
        pop rax
        mov dword[rbp - 48], eax
        xor esi, esi
        lea r15, [frame]
cmm_LBB5_14:
        mov eax, esi
        xor edx, edx
        push 3
        pop rdi
        div edi
        movsxd rcx, ecx
        cmp rsi, rcx
        jge cmm_LBB5_25
        mov dword[rbp - 52], eax
        imul r12d, eax, 150
        mov qword[rbp - 96], rsi
        mov ebx, dword[r9 + 4*rsi]
        mov qword[rbp - 80], rbx
        lea edi, [r12 + 24]
        imul r14d, edx, 63
        lea esi, [r14 + 43]
        mov dword[rbp - 60], edi
        mov dword[rbp - 56], esi
        mov edx, 142
        push 54
        pop rcx
        mov r8d, 16777215
        call panel_box
        lea eax, [rbx + 48]
        mov byte[tmp_path+4], al
        lea ebx, [r12 + 62]
        lea esi, [r14 + 50]
        mov edi, ebx
        mov edx, 2236962
        lea rcx, [tmp_path]
        call draw_text
        lea r13d, [r14 + 71]
        mov rdi, qword[rbp - 80]
        call GetDiskSizeInMb
        mov edi, ebx
        mov esi, r13d
        mov edx, 5592405
        mov rcx, rax
        call draw_text
        lea edi, [r12 + 102]
        mov esi, r13d
        lea rbx, [disk_icon]
        mov edx, 5592405
        lea rcx, [cmm_L_str_2]
        call draw_text
        mov qword[rbp - 72], r12
        lea ecx, [r12 + 34]
        mov qword[rbp - 88], r14
        lea edx, [r14 + 53]
        mov eax, dword[frame_w]
        cmp ecx, eax
        setl sil
        mov ecx, dword[frame_h]
        cmp edx, ecx
        setl dl
        and dl, sil
        cmp dl, 1
        jne cmm_LBB5_22
        imul edx, dword[rbp - 52], 189
        mov esi, dword[rbp - 48]
        sub esi, edx
        add ecx, dword[rbp - 44]
        add ecx, edx
        push 18
        pop rdi
        cmp ecx, edi
        cmovge ecx, edi
        mov edx, eax
        mov r8, qword[rbp - 72]
        sub edx, r8d
        add edx, -34
        cmp edx, 18
        cmovge edx, edi
        imul esi, eax
        add esi, r8d
        add esi, 34
        xor edi, edi
cmm_LBB5_17:
        cmp rdi, rcx
        je cmm_LBB5_22
        imul r8, rdi, 72
        add r8, rbx
        add r8, 2
        xor r9d, r9d
cmm_LBB5_19:
        cmp rdx, r9
        je cmm_LBB5_20
        movzx r10d, word[r8 + 4*r9 - 2]
        movzx r11d, byte[r8 + 4*r9]
        shl r11d, 16
        or r11d, r10d
        lea r10d, [rsi + r9]
        mov dword[r15 + 4*r10], r11d
        inc r9
        jmp cmm_LBB5_19
cmm_LBB5_20:
        inc rdi
        add rsi, rax
        jmp cmm_LBB5_17
cmm_LBB5_22:
        mov rax, qword[rbp - 80]
        cmp dword[selected], eax
        jne cmm_LBB5_24
        cmp dword[mode], 2
        mov r13d, 33023
        mov eax, 7697545
        cmove r13d, eax
        mov r12d, dword[rbp - 60]
        mov edi, r12d
        mov esi, dword[rbp - 56]
        mov edx, 142
        push 2
        pop rbx
        mov ecx, ebx
        mov r8d, r13d
        call DrawBar
        mov r14, qword[rbp - 88]
        lea esi, [r14 + 95]
        mov edi, r12d
        mov edx, 142
        mov ecx, ebx
        mov r8d, r13d
        call DrawBar
        add r14d, 45
        mov edi, r12d
        mov esi, r14d
        mov edx, ebx
        mov rbx, qword[rbp - 72]
        push 50
        pop r12
        mov ecx, r12d
        mov r8d, r13d
        call DrawBar
        add ebx, 164
        mov edi, ebx
        mov esi, r14d
        push 2
        pop rdx
        mov ecx, r12d
        mov r8d, r13d
        call DrawBar
cmm_LBB5_24:
        mov rsi, qword[rbp - 96]
        inc rsi
        add dword[rbp - 44], -63
        mov ecx, dword[disk_num]
        add dword[rbp - 48], 63
        lea r9, [disk_list]
        jmp cmm_LBB5_14
cmm_LBB5_25:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB5_3:
        lea rcx, [cmm_L_str]
        push 36
        pop rbx
        push 55
        pop rsi
        mov edi, ebx
        mov edx, 15330802
        call draw_text
        lea rcx, [cmm_L_str_1]
        push 75
        pop rsi
        mov edi, ebx
        mov edx, 16746632
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
DrawTmpDisks:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call GetDisks
        mov ebx, eax
        cmp dword[grid], 0
        je cmm_LBB6_1
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawGrid
cmm_LBB6_1:
        xor r14d, r14d
        push 40
        pop r15
        lea r12, [tmp_path]
        push 36
        pop r13
cmm_LBB6_2:
        cmp r15d, 230
        je cmm_LBB6_9
        cmp r14d, dword[selected]
        jne cmm_LBB6_5
        lea esi, [r15 - 2]
        push 24
        pop rdi
        mov edx, 592
        push 19
        pop rcx
        mov r8d, 3561074
        call panel_box
cmm_LBB6_5:
        lea eax, [r14 + 48]
        mov byte[tmp_path+4], al
        mov edi, r13d
        mov esi, r15d
        mov edx, 15330802
        mov rcx, r12
        call draw_text
        bt ebx, r14d
        jae cmm_LBB6_7
        mov edi, r14d
        call GetDiskSizeInMb
        mov edi, 176
        mov esi, r15d
        mov edx, 15330802
        mov rcx, rax
        call draw_text
        mov edi, 241
        mov esi, r15d
        mov edx, 11320525
        lea rcx, [cmm_L_str_2]
        jmp cmm_LBB6_8
cmm_LBB6_7:
        mov edi, 176
        mov esi, r15d
        mov edx, 15330802
        lea rcx, [cmm_L_str_3]
cmm_LBB6_8:
        call draw_text
        inc r14d
        add r15d, 19
        jmp cmm_LBB6_2
cmm_LBB6_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SuggestedSize:
        push rbp
        mov rbp, rsp
        call free_bytes
        cmp rax, 173015040
        jae cmm_LBB7_2
        push 33
        pop rax
        jmp cmm_LBB7_3
cmm_LBB7_2:
        mov rcx, rax
        mov esi, 5242880
        xor edx, edx
        div rsi
        mov rdx, rax
        shr rcx, 20
        cmp rcx, 5125
        mov eax, 1024
        cmovb eax, edx
cmm_LBB7_3:
        pop rbp
        ret
DrawWindowContent:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call read_button_style
        call clear_canvas
        lea rcx, [cmm_L_str_4]
        push 24
        pop rdi
        push 12
        pop rbx
        mov esi, ebx
        mov edx, 11397364
        call draw_text
        lea rcx, [cmm_L_str_5]
        mov edi, 440
        mov esi, ebx
        mov edx, 11320525
        call draw_text
        call free_bytes
        shr rax, 20
        mov edi, eax
        call itoa
        mov edi, 513
        mov esi, ebx
        mov edx, 15330802
        mov rcx, rax
        call draw_text
        lea rcx, [cmm_L_str_2]
        mov edi, 592
        mov esi, ebx
        mov edx, 11320525
        call draw_text
        call DrawTmpDisks
        cmp dword[mode], 0
        je cmm_LBB8_5
        push 116
        pop rbx
        push 24
        pop r14
        mov edi, 374
        mov esi, 244
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 2505548
        call panel_button
        mov edi, 500
        mov esi, 244
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 2505548
        call panel_button
        lea rcx, [cmm_L_str_6]
        mov edi, 512
        mov esi, 248
        mov edx, 15330802
        call draw_text
        cmp dword[mode], 3
        jne cmm_LBB8_3
        lea rcx, [cmm_L_str_7]
        push 30
        pop rdi
        mov esi, 248
        mov edx, 15330802
        call draw_text
        lea rcx, [cmm_L_str_8]
        mov edi, 384
        jmp cmm_LBB8_8
cmm_LBB8_5:
        push 8
        pop rbx
        push 80
        pop rdx
        push 24
        pop r14
        mov edi, 232
        mov esi, ebx
        mov ecx, r14d
        mov r8d, 2505548
        call panel_button
        lea rcx, [cmm_L_str_12]
        push 12
        pop r15
        mov edi, 242
        mov esi, r15d
        mov edx, 15330802
        call draw_text
        push 110
        pop rdx
        mov edi, 320
        mov esi, ebx
        mov ecx, r14d
        mov r8d, 2505548
        call panel_button
        lea rcx, [cmm_L_str_13]
        mov edi, 326
        mov esi, r15d
        mov edx, 15330802
        call draw_text
        mov edi, dword[next_size]
        test edi, edi
        jne cmm_LBB8_7
        call SuggestedSize
        mov edi, eax
        mov dword[next_size], eax
cmm_LBB8_7:
        call itoa
        push 12
        pop rbx
        mov edi, 359
        mov esi, ebx
        mov edx, 15330802
        mov rcx, rax
        call draw_text
        lea rcx, [cmm_L_str_2]
        mov edi, 398
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        push 24
        pop rbx
        mov edi, ebx
        mov esi, 244
        mov edx, 170
        mov ecx, ebx
        mov r8d, 2505548
        call panel_button
        mov edi, 210
        mov esi, 244
        mov edx, 170
        mov ecx, ebx
        mov r8d, 2505548
        call panel_button
        mov edi, 396
        mov esi, 244
        mov edx, 170
        mov ecx, ebx
        mov r8d, 2505548
        call panel_button
        push 64
        pop rdx
        mov edi, 572
        mov esi, 244
        mov ecx, ebx
        mov r8d, 2505548
        call panel_button
        cmp dword[grid], 0
        lea rax, [cmm_L_str_15]
        lea rcx, [cmm_L_str_14]
        cmove rcx, rax
        mov edi, 576
        mov esi, 248
        mov edx, 15330802
        call draw_text
        cmp dword[grid], 0
        lea rax, [cmm_L_str_17]
        lea rcx, [cmm_L_str_16]
        cmove rcx, rax
        push 34
        pop rdi
        mov esi, 248
        mov edx, 15330802
        call draw_text
        lea rcx, [cmm_L_str_18]
        mov edi, 220
        mov esi, 248
        mov edx, 15330802
        call draw_text
        lea rcx, [cmm_L_str_19]
        mov edi, 406
cmm_LBB8_8:
        mov esi, 248
        mov edx, 15330802
cmm_LBB8_9:
        call draw_text
cmm_LBB8_10:
        mov rcx, qword[message]
        test rcx, rcx
        je cmm_LBB8_12
        push 30
        pop rdi
        mov esi, 293
        mov edx, 11397364
cmm_LBB8_14:
        call draw_text
        jmp cmm_LBB8_15
cmm_LBB8_12:
        cmp dword[mode], 0
        je cmm_LBB8_13
cmm_LBB8_15:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp present_canvas
cmm_LBB8_3:
        lea rcx, [cmm_L_str_9]
        push 30
        pop rdi
        mov esi, 248
        mov edx, 15330802
        call draw_text
        mov edi, dword[new_disk_size]
        call itoa
        mov edi, 226
        mov esi, 248
        mov edx, 15330802
        mov rcx, rax
        call draw_text
        lea rcx, [cmm_L_str_10]
        mov edi, 384
        mov esi, 248
        mov edx, 15330802
        call draw_text
        cmp dword[mode], 2
        jne cmm_LBB8_10
        lea rcx, [cmm_L_str_11]
        push 30
        pop rdi
        mov esi, 272
        mov edx, 11320525
        jmp cmm_LBB8_9
cmm_LBB8_13:
        lea rcx, [cmm_L_str_20]
        push 30
        pop rdi
        mov esi, 293
        mov edx, 11320525
        jmp cmm_LBB8_14
GetNewSizeDisk:
        push rbp
        mov rbp, rsp
        mov dword[mode], edi
        and qword[message], 0
        cmp edi, 1
        je cmm_LBB9_1
        mov eax, dword[next_size]
        jmp cmm_LBB9_3
cmm_LBB9_1:
        push 64
        pop rax
cmm_LBB9_3:
        mov dword[new_disk_size], eax
        or dword[digits], -1
        pop rbp
        ret
ValidSize:
        push rbp
        mov rbp, rsp
        mov eax, dword[new_disk_size]
        add eax, -33
        cmp eax, 992
        jae cmm_LBB10_2
        push 1
        pop rax
        jmp cmm_LBB10_3
cmm_LBB10_2:
        lea rax, [cmm_L_str_21]
        mov qword[message], rax
        xor eax, eax
cmm_LBB10_3:
        pop rbp
        ret
AddDisk:
        mov eax, dword[new_disk_size]
        add eax, -33
        cmp eax, 991
        ja cmm_LBB11_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[mode], 2
        jne cmm_LBB11_4
        xor ebx, ebx
        call GetDisks
        lea rcx, [cmm_L_str_22]
        lea rdx, [mode]
cmm_LBB11_6:
        cmp ebx, 10
        je cmm_LBB11_13
        bt eax, ebx
        jae cmm_LBB11_9
        inc ebx
        jmp cmm_LBB11_6
cmm_LBB11_1:
        lea rcx, [cmm_L_str_21]
        jmp cmm_LBB11_2
cmm_LBB11_4:
        mov ebx, dword[selected]
        jmp cmm_LBB11_10
cmm_LBB11_9:
        mov dword[selected], ebx
cmm_LBB11_10:
        and dword[mode], 0
        mov edx, dword[new_disk_size]
        push 2
        pop rdi
        mov esi, ebx
        call disk_call
        test rax, rax
        je cmm_LBB11_12
        lea rcx, [failure]
        jmp cmm_LBB11_14
cmm_LBB11_12:
        lea rcx, [cmm_L_str_23]
        lea rdx, [next_size]
cmm_LBB11_13:
        and dword[rdx], 0
cmm_LBB11_14:
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB11_2:
        mov qword[message], rcx
        ret
DelDisk:
        push rbp
        mov rbp, rsp
        mov esi, dword[selected]
        push 3
        pop rdi
        xor edx, edx
        call disk_call
        and dword[mode], 0
        test rax, rax
        je cmm_LBB12_2
        lea rcx, [failure]
        jmp cmm_LBB12_3
cmm_LBB12_2:
        and dword[next_size], 0
        lea rcx, [cmm_L_str_25]
cmm_LBB12_3:
        cmp rax, -12
        lea rax, [cmm_L_str_24]
        cmovne rax, rcx
        mov qword[message], rax
        pop rbp
        ret
OpenTmpDisk:
        push rbp
        mov rbp, rsp
        mov al, byte[selected]
        add al, 48
        mov byte[tmp_path+4], al
        lea rsi, [tmp_path]
        lea rdi, [cmm_L_str_26]
        call spawn_checked
        test rax, rax
        jns cmm_LBB13_2
        lea rax, [failure]
        mov qword[message], rax
cmm_LBB13_2:
        pop rbp
        ret
EditSize:
        cmp edi, 15
        jne cmm_LBB14_5
        cmp dword[mode], 2
        jne cmm_LBB14_5
        mov eax, dword[new_disk_size]
        lea ecx, [rax - 33]
        cmp ecx, 992
        jae cmm_LBB14_3
        mov dword[next_size], eax
        and dword[mode], 0
        and qword[message], 0
        jmp cmm_LBB14_16
cmm_LBB14_5:
        cmp edi, 14
        je cmm_LBB14_9
        cmp edi, 338
        je cmm_LBB14_8
        cmp edi, 28
        jne cmm_LBB14_14
cmm_LBB14_8:
        push rbp
        mov rbp, rsp
        call AddDisk
        push 1
        pop rax
        pop rbp
        ret
cmm_LBB14_3:
        lea rax, [cmm_L_str_21]
        mov qword[message], rax
cmm_LBB14_16:
        push 1
        pop rax
        ret
cmm_LBB14_9:
        mov ecx, dword[digits]
        test ecx, ecx
        je cmm_LBB14_10
        and qword[message], 0
        test ecx, ecx
        js cmm_LBB14_12
        mov eax, dword[new_disk_size]
        push 10
        pop rsi
        cdq
        idiv esi
        mov dword[new_disk_size], eax
        dec ecx
        mov dword[digits], ecx
        jmp cmm_LBB14_16
cmm_LBB14_14:
        lea eax, [rsi - 58]
        cmp eax, -10
        setb cl
        mov eax, dword[digits]
        cmp eax, 4
        sete dl
        or dl, cl
        je cmm_LBB14_15
cmm_LBB14_10:
        xor eax, eax
        ret
cmm_LBB14_15:
        imul ecx, dword[new_disk_size], 10
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        cmovs ecx, edx
        inc eax
        and qword[message], 0
        add ecx, esi
        add ecx, -48
        mov dword[new_disk_size], ecx
        mov dword[digits], eax
        jmp cmm_LBB14_16
cmm_LBB14_12:
        and dword[new_disk_size], 0
        and dword[digits], 0
        jmp cmm_LBB14_16
DiskAction:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov ebx, edi
        call GetDisks
        mov ecx, dword[selected]
        push 1
        pop rdx
        shl edx, cl
        and qword[message], 0
        cmp ebx, 338
        je cmm_LBB15_3
        and edx, eax
        cmp ebx, 60
        je cmm_LBB15_5
        cmp ebx, 15
        jne cmm_LBB15_7
cmm_LBB15_3:
        and qword[message], 0
        mov dword[mode], 2
        mov eax, dword[next_size]
        mov dword[new_disk_size], eax
        or dword[digits], -1
        cmp ebx, 15
        je cmm_LBB15_19
        call AddDisk
        jmp cmm_LBB15_19
cmm_LBB15_5:
        cmp dword[grid], 0
        je cmm_LBB15_10
        mov dword[mode], 2
        and qword[message], 0
        mov eax, dword[next_size]
        mov dword[new_disk_size], eax
cmm_LBB15_16:
        or dword[digits], -1
        jmp cmm_LBB15_19
cmm_LBB15_7:
        test edx, edx
        je cmm_LBB15_12
        cmp ebx, 28
        jne cmm_LBB15_13
        call OpenTmpDisk
        jmp cmm_LBB15_19
cmm_LBB15_10:
        test edx, edx
        je cmm_LBB15_15
        lea rax, [cmm_L_str_27]
        jmp cmm_LBB15_18
cmm_LBB15_12:
        lea rax, [cmm_L_str_28]
        jmp cmm_LBB15_18
cmm_LBB15_13:
        or ecx, r14d
        je cmm_LBB15_17
        mov dword[mode], 3
        jmp cmm_LBB15_19
cmm_LBB15_15:
        mov dword[mode], 1
        and qword[message], 0
        mov dword[new_disk_size], 64
        jmp cmm_LBB15_16
cmm_LBB15_17:
        lea rax, [cmm_L_str_29]
cmm_LBB15_18:
        mov qword[message], rax
cmm_LBB15_19:
        push 1
        pop rax
        pop rbx
        pop r14
        pop rbp
        ret
ToggleView:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[grid], 0
        sete al
        and qword[message], 0
        mov dword[grid], eax
        push 1
        pop rax
        pop rbp
        ret
MoveSelection:
        push rbp
        mov rbp, rsp
        cmp dword[grid], 0
        je cmm_LBB17_5
        mov edx, dword[disk_num]
        mov esi, dword[selected]
        xor eax, eax
        test edx, edx
        mov ecx, 0
        cmovg ecx, edx
        lea r8, [disk_list]
cmm_LBB17_2:
        cmp rcx, rax
        je cmm_LBB17_8
        cmp dword[r8], esi
        je cmm_LBB17_7
        inc rax
        add r8, 4
        jmp cmm_LBB17_2
cmm_LBB17_5:
        lea ecx, [rdi - 2]
        xor eax, eax
        cmp ecx, -3
        jb cmm_LBB17_12
        add edi, dword[selected]
        cmp edi, 9
        jbe cmm_LBB17_11
        jmp cmm_LBB17_12
cmm_LBB17_7:
        mov ecx, eax
cmm_LBB17_8:
        xor eax, eax
        cmp ecx, edx
        je cmm_LBB17_12
        add ecx, edi
        sets sil
        cmp ecx, edx
        setge dl
        or dl, sil
        jne cmm_LBB17_12
        mov eax, ecx
        lea rcx, [disk_list]
        mov edi, dword[rcx + 4*rax]
cmm_LBB17_11:
        mov dword[selected], edi
        and qword[message], 0
        push 1
        pop rax
cmm_LBB17_12:
        pop rbp
        ret
MousePress:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movzx ecx, di
        mov edx, dword[mode]
        test edx, edx
        je cmm_LBB18_5
        add edi, -17563648
        xor eax, eax
        cmp edi, -1572864
        jb cmm_LBB18_40
        lea esi, [rcx - 374]
        cmp esi, 115
        ja cmm_LBB18_8
        cmp edx, 3
        jne cmm_LBB18_23
        call DelDisk
        jmp cmm_LBB18_39
cmm_LBB18_5:
        lea eax, [rdi - 524288]
        cmp eax, 1572863
        ja cmm_LBB18_12
        lea eax, [rcx - 232]
        cmp eax, 79
        ja cmm_LBB18_10
        mov edi, 338
        jmp cmm_LBB18_37
cmm_LBB18_8:
        add ecx, -500
        cmp ecx, 115
        ja cmm_LBB18_40
        and dword[mode], 0
        jmp cmm_LBB18_22
cmm_LBB18_10:
        lea eax, [rcx - 320]
        cmp eax, 109
        ja cmm_LBB18_12
        push 15
        jmp cmm_LBB18_36
cmm_LBB18_12:
        lea eax, [rdi - 2490368]
        cmp eax, 12451840
        setb al
        lea r8d, [rcx - 24]
        cmp r8d, 592
        setb dl
        and dl, al
        cmp dl, 1
        jne cmm_LBB18_19
        shr edi, 16
        lea eax, [rdi - 38]
        xor ecx, ecx
        push 19
        pop rsi
        xor edx, edx
        div esi
        cmp dword[grid], 0
        je cmm_LBB18_24
        mov r10d, dword[disk_num]
        test r10d, r10d
        mov r9d, 0
        cmovg r9d, r10d
        add edi, -43
        push 3
        pop r11
cmm_LBB18_15:
        mov eax, ecx
        xor edx, edx
        div r11d
        cmp r9d, ecx
        je cmm_LBB18_26
        mov esi, eax
        mov eax, ecx
        xor edx, edx
        div r11d
        imul eax, eax, -150
        add eax, r8d
        cmp eax, 141
        ja cmm_LBB18_18
        imul eax, esi, 189
        add eax, edi
        cmp eax, 54
        jb cmm_LBB18_25
cmm_LBB18_18:
        inc ecx
        add edi, -63
        jmp cmm_LBB18_15
cmm_LBB18_19:
        add edi, -17563648
        xor eax, eax
        cmp edi, -1572864
        jb cmm_LBB18_40
        lea edx, [rcx - 572]
        cmp edx, 63
        ja cmm_LBB18_32
        xor eax, eax
        cmp dword[grid], 0
        sete al
        mov dword[grid], eax
cmm_LBB18_22:
        and qword[message], 0
        jmp cmm_LBB18_39
cmm_LBB18_23:
        call AddDisk
        jmp cmm_LBB18_39
cmm_LBB18_24:
        mov ebx, eax
        jmp cmm_LBB18_28
cmm_LBB18_25:
        mov r9d, ecx
cmm_LBB18_26:
        xor eax, eax
        cmp r9d, r10d
        je cmm_LBB18_40
        mov eax, r9d
        lea rcx, [disk_list]
        mov ebx, dword[rcx + 4*rax]
cmm_LBB18_28:
        and qword[message], 0
        cmp dword[selected], ebx
        jne cmm_LBB18_31
        call GetDisks
        bt eax, ebx
        jae cmm_LBB18_31
        call OpenTmpDisk
cmm_LBB18_31:
        mov dword[selected], ebx
        jmp cmm_LBB18_39
cmm_LBB18_32:
        cmp r8d, 169
        ja cmm_LBB18_34
        push 60
        jmp cmm_LBB18_36
cmm_LBB18_34:
        lea edx, [rcx - 210]
        cmp edx, 169
        ja cmm_LBB18_41
        push 28
cmm_LBB18_36:
        pop rdi
cmm_LBB18_37:
        xor esi, esi
cmm_LBB18_38:
        call DiskAction
cmm_LBB18_39:
        push 1
        pop rax
cmm_LBB18_40:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB18_41:
        add ecx, -396
        cmp ecx, 169
        ja cmm_LBB18_40
        call mouse_shift
        mov edi, 339
        mov esi, eax
        jmp cmm_LBB18_38
KeyPress:
        push rbp
        mov rbp, rsp
        mov esi, edi
        xor eax, eax
        test si, si
        js cmm_LBB19_13
        mov edi, esi
        shr edi, 8
        and edi, 511
        mov ecx, dword[mode]
        cmp edi, 1
        jne cmm_LBB19_6
        test ecx, ecx
        je cmm_LBB19_11
        and dword[mode], 0
cmm_LBB19_4:
        and qword[message], 0
cmm_LBB19_5:
        push 1
        jmp cmm_LBB19_12
cmm_LBB19_6:
        lea edx, [rcx - 1]
        cmp edx, 1
        ja cmm_LBB19_8
        movzx esi, sil
        pop rbp
        jmp EditSize
cmm_LBB19_8:
        cmp ecx, 3
        jne cmm_LBB19_14
        cmp edi, 28
        jne cmm_LBB19_13
        call DelDisk
        jmp cmm_LBB19_5
cmm_LBB19_11:
        push -1
cmm_LBB19_12:
        pop rax
cmm_LBB19_13:
        pop rbp
        ret
cmm_LBB19_14:
        lea ecx, [rdi - 338]
        cmp ecx, 2
        jb cmm_LBB19_27
        cmp edi, 15
        je cmm_LBB19_27
        cmp edi, 28
        je cmm_LBB19_27
        cmp edi, 60
        je cmm_LBB19_27
        cmp edi, 63
        je cmm_LBB19_33
        cmp edi, 64
        je cmm_LBB19_29
        cmp edi, 65
        je cmm_LBB19_32
        cmp edi, 336
        je cmm_LBB19_28
        cmp edi, 331
        je cmm_LBB19_30
        cmp edi, 333
        je cmm_LBB19_31
        cmp edi, 328
        jne cmm_LBB19_13
        push -1
        jmp cmm_LBB19_26
cmm_LBB19_27:
        shr esi, 24
        call DiskAction
        jmp cmm_LBB19_5
cmm_LBB19_28:
        push 1
        jmp cmm_LBB19_26
cmm_LBB19_29:
        xor eax, eax
        cmp dword[grid], 0
        sete al
        mov dword[grid], eax
        jmp cmm_LBB19_4
cmm_LBB19_30:
        push -3
        jmp cmm_LBB19_26
cmm_LBB19_31:
        push 3
cmm_LBB19_26:
        pop rdi
        pop rbp
        jmp MoveSelection
cmm_LBB19_32:
        lea rdi, [cmm_L_str_30]
        xor esi, esi
        call spawn_checked
        sar rax, 63
        lea rcx, [failure]
        and rcx, rax
        mov qword[message], rcx
        jmp cmm_LBB19_5
cmm_LBB19_33:
        and dword[next_size], 0
        jmp cmm_LBB19_4
Main_Window:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        mov eax, ebx
cmm_LBB20_1:
        test eax, eax
        je cmm_LBB20_3
        call DrawWindowContent
cmm_LBB20_3:
        call wait_input
        mov ecx, eax
        bt eax, 11
        mov eax, ebx
        jb cmm_LBB20_8
        test cl, 1
        jne cmm_LBB20_5
        xor eax, eax
        test cl, 2
        je cmm_LBB20_8
        call click_event
        mov edi, eax
        call MousePress
        jmp cmm_LBB20_8
cmm_LBB20_5:
        call tmp_key
        mov edi, eax
        call KeyPress
cmm_LBB20_8:
        test eax, eax
        jns cmm_LBB20_1
        add rsp, 8
        pop rbx
        pop rbp
        ret
Console_Work:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsx r14d, byte[rdi + 1]
        lea eax, [r14 - 58]
        push 2
        pop rbx
        cmp al, -10
        jb cmm_LBB21_18
        add r14d, -48
        movzx eax, byte[rdi]
        or eax, 32
        cmp eax, 97
        je cmm_LBB21_5
        cmp eax, 100
        jne cmm_LBB21_18
        cmp byte[rdi + 2], 0
        jne cmm_LBB21_18
        push 3
        pop rdi
        mov esi, r14d
        xor edx, edx
        jmp cmm_LBB21_10
cmm_LBB21_5:
        mov al, byte[rdi + 2]
        test al, al
        je cmm_LBB21_6
        and al, -33
        cmp al, 83
        jne cmm_LBB21_18
        mov al, byte[rdi + 3]
        test al, al
        je cmm_LBB21_18
        add rdi, 4
        mov si, 10
        xor ecx, ecx
cmm_LBB21_15:
        test al, al
        je cmm_LBB21_8
        lea edx, [rax - 58]
        cmp dl, -10
        jb cmm_LBB21_18
        add al, -48
        movzx r8d, al
        mov eax, 1024
        sub eax, r8d
        xor edx, edx
        div si
        movzx eax, ax
        cmp ecx, eax
        jg cmm_LBB21_18
        imul ecx, ecx, 10
        add ecx, r8d
        mov al, byte[rdi]
        inc rdi
        jmp cmm_LBB21_15
cmm_LBB21_6:
        call free_bytes
        mov rsi, rax
        mov ecx, 5242880
        xor edx, edx
        div rcx
        shr rsi, 20
        mov ecx, 1024
        cmp rsi, 5124
        ja cmm_LBB21_9
        mov ecx, eax
cmm_LBB21_8:
        cmp ecx, 33
        jl cmm_LBB21_18
cmm_LBB21_9:
        push 2
        pop rdi
        mov esi, r14d
        mov edx, ecx
cmm_LBB21_10:
        call disk_call
        xor ebx, ebx
        test rax, rax
        setne bl
cmm_LBB21_18:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_entry:
        test rdi, rdi
        je Main_Window
        cmp byte[rdi], 0
        je Main_Window
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call Console_Work
        mov ebx, eax
        test eax, eax
        lea rax, [cmm_L_str_33]
        lea rcx, [cmm_L_str_32]
        cmove rcx, rax
        cmp ebx, 2
        lea rdx, [cmm_L_str_31]
        cmovne rdx, rcx
        xor eax, eax
cmm_LBB22_3:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne cmm_LBB22_3
        push 14
        pop rdi
        push 1
        pop rsi
        xor r8d, r8d
        call native_call
        mov esi, ebx
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
DrawBar:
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
cmm_LBB23_1:
        cmp rsi, rcx
        jge cmm_LBB23_6
        mov r11, rax
cmm_LBB23_3:
        cmp r11, rdx
        jge cmm_LBB23_4
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB23_3
cmm_LBB23_4:
        inc rsi
        add rdi, r9
        jmp cmm_LBB23_1
cmm_LBB23_6:
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 78,111,32,100,105,115,107,115,32,97,100,100,101,100,32,121,101,116,46,0
cmm_L_str_1:
        db 80,114,101,115,115,32,73,110,115,101,114,116,32,116,111,32,97,100,100,32,47,116,109,112,48,47,46,0
cmm_L_str_2:
        db 77,105,66,0
cmm_L_str_3:
        db 65,118,97,105,108,97,98,108,101,32,115,108,111,116,0
cmm_L_str_4:
        db 84,101,109,112,111,114,97,114,121,32,70,65,84,51,50,32,118,111,108,117,109,101,115,0
cmm_L_str_5:
        db 70,114,101,101,32,82,65,77,0
cmm_L_str_6:
        db 69,115,99,32,67,97,110,99,101,108,0
cmm_L_str_7:
        db 82,101,109,111,118,101,32,118,111,108,117,109,101,32,97,110,100,32,97,108,108,32,105,116,115,32,102,105,108,101,115,63,0
cmm_L_str_8:
        db 69,110,116,101,114,32,82,101,109,111,118,101,0
cmm_L_str_9:
        db 83,105,122,101,32,105,110,32,77,105,66,32,40,51,51,45,49,48,50,52,41,0
cmm_L_str_10:
        db 69,110,116,101,114,32,67,114,101,97,116,101,0
cmm_L_str_11:
        db 70,105,114,115,116,32,97,118,97,105,108,97,98,108,101,32,115,108,111,116,46,32,84,97,98,32,107,101,101,112,115,32,115,105,122,101,32,102,111,114,32,73,110,115,101,114,116,46,0
cmm_L_str_12:
        db 73,110,115,32,65,100,100,0
cmm_L_str_13:
        db 84,97,98,0
cmm_L_str_14:
        db 70,54,32,76,105,115,116,0
cmm_L_str_15:
        db 70,54,32,71,114,105,100,0
cmm_L_str_16:
        db 70,50,32,65,100,100,0
cmm_L_str_17:
        db 70,50,32,67,114,101,97,116,101,0
cmm_L_str_18:
        db 69,110,116,101,114,32,79,112,101,110,0
cmm_L_str_19:
        db 68,101,108,32,82,101,109,111,118,101,0
cmm_L_str_20:
        db 73,110,115,101,114,116,32,97,100,100,115,32,102,105,114,115,116,32,102,114,101,101,32,115,108,111,116,32,32,32,70,53,32,82,101,102,114,101,115,104,32,32,32,70,55,32,68,105,115,107,32,105,109,97,103,101,115,0
        align 16
failure:
        db 67,111,117,108,100,32,110,111,116,32,99,111,109,112,108,101,116,101,32,116,104,101,32,111,112,101,114,97,116,105,111,110,46,0
cmm_L_str_21:
        db 69,110,116,101,114,32,97,32,115,105,122,101,32,98,101,116,119,101,101,110,32,51,51,32,97,110,100,32,49,48,50,52,32,77,105,66,46,0
cmm_L_str_22:
        db 65,108,108,32,116,101,110,32,116,101,109,112,111,114,97,114,121,32,100,105,115,107,32,115,108,111,116,115,32,97,114,101,32,105,110,32,117,115,101,46,0
cmm_L_str_23:
        db 86,111,108,117,109,101,32,99,114,101,97,116,101,100,46,0
cmm_L_str_24:
        db 67,108,111,115,101,32,102,105,108,101,115,32,97,110,100,32,102,105,110,105,115,104,32,119,114,105,116,101,115,32,111,110,32,116,104,105,115,32,118,111,108,117,109,101,32,102,105,114,115,116,46,0
cmm_L_str_25:
        db 86,111,108,117,109,101,32,114,101,109,111,118,101,100,46,0
cmm_L_str_26:
        db 47,80,82,79,71,82,65,77,83,47,70,73,76,69,83,46,66,73,78,0
cmm_L_str_27:
        db 84,104,105,115,32,100,105,115,107,32,115,108,111,116,32,105,115,32,97,108,114,101,97,100,121,32,105,110,32,117,115,101,46,0
cmm_L_str_28:
        db 84,104,105,115,32,100,105,115,107,32,115,108,111,116,32,105,115,32,101,109,112,116,121,46,0
cmm_L_str_29:
        db 83,121,115,116,101,109,32,100,105,115,107,32,47,116,109,112,48,47,32,112,114,111,116,101,99,116,101,100,46,32,72,111,108,100,32,83,104,105,102,116,32,116,111,32,114,101,109,111,118,101,46,0
cmm_L_str_30:
        db 47,80,82,79,71,82,65,77,83,47,86,73,82,84,68,73,83,75,46,66,73,78,0
cmm_L_str_31:
        db 85,115,97,103,101,58,32,116,109,112,100,105,115,107,32,97,78,91,115,77,105,66,93,32,124,32,100,78,10,0
cmm_L_str_32:
        db 84,109,112,68,105,115,107,32,111,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,10,0
cmm_L_str_33:
        db 84,109,112,68,105,115,107,32,111,112,101,114,97,116,105,111,110,32,99,111,109,112,108,101,116,101,100,32,115,117,99,99,101,115,115,102,117,108,108,121,10,0
align 16
cmm_initial:
        tmp_path = cmm_rw + ($ - cmm_initial)
        db 47,116,109,112,35,47,0,0
        align 4
        grid = cmm_rw + ($ - cmm_initial)
        dd 1
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
disk_num:
        dd 0
        align 16
disk_list:
        rb 40
        align 4
mode:
        dd 0
        align 4
selected:
        dd 0
        align 4
new_disk_size:
        dd 0
        align 4
next_size:
        dd 0
        align 8
message:
        dq 0
        align 4
digits:
        dd 0
        align 1
itoa.buf:
        rb 12
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
