; Generated native x86-64 assembly.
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
cmm_LBB2_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB2_1
        test edi, edi
        js cmm_LBB2_4
        inc rcx
        jmp cmm_LBB2_5
cmm_LBB2_4:
        mov byte[rcx], 45
cmm_LBB2_5:
        mov rax, rcx
        pop rbp
        ret
DrawTmpDisks:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor ebx, ebx
        push 40
        pop r14
        call GetDisks
        mov r15d, eax
        lea r12, [tmp_path]
        push 36
        pop r13
cmm_LBB3_1:
        cmp r14d, 230
        je cmm_LBB3_8
        cmp ebx, dword[selected]
        jne cmm_LBB3_4
        lea esi, [r14 - 2]
        push 24
        pop rdi
        mov edx, 592
        push 19
        pop rcx
        mov r8d, 3561074
        call panel_box
cmm_LBB3_4:
        lea eax, [rbx + 48]
        mov byte[tmp_path+4], al
        mov edi, r13d
        mov esi, r14d
        mov edx, 15330802
        mov rcx, r12
        call draw_text
        bt r15d, ebx
        jae cmm_LBB3_6
        mov edi, ebx
        call GetDiskSizeInMb
        mov edi, 176
        mov esi, r14d
        mov edx, 15330802
        mov rcx, rax
        call draw_text
        mov edi, 241
        mov esi, r14d
        mov edx, 11320525
        lea rcx, [cmm_L_str]
        jmp cmm_LBB3_7
cmm_LBB3_6:
        mov edi, 176
        mov esi, r14d
        mov edx, 15330802
        lea rcx, [cmm_L_str_1]
cmm_LBB3_7:
        call draw_text
        inc ebx
        add r14d, 19
        jmp cmm_LBB3_1
cmm_LBB3_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawWindowContent:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call read_button_style
        call clear_canvas
        lea rcx, [cmm_L_str_2]
        push 24
        pop rdi
        push 12
        pop rbx
        mov esi, ebx
        mov edx, 11397364
        call draw_text
        lea rcx, [cmm_L_str_3]
        mov edi, 437
        mov esi, ebx
        mov edx, 11320525
        call draw_text
        call DrawTmpDisks
        mov eax, dword[mode]
        cmp eax, 2
        je cmm_LBB4_3
        cmp eax, 1
        jne cmm_LBB4_4
        lea rcx, [cmm_L_str_4]
        push 30
        pop rbx
        mov edi, ebx
        mov esi, 246
        mov edx, 15330802
        call draw_text
        mov edi, dword[new_disk_size]
        call itoa
        mov edi, 275
        mov esi, 246
        mov edx, 15330802
        mov rcx, rax
        call draw_text
        lea rcx, [cmm_L_str_5]
        mov edi, ebx
        mov esi, 269
        mov edx, 11320525
        jmp cmm_LBB4_6
cmm_LBB4_3:
        lea rcx, [cmm_L_str_6]
        push 30
        pop rdi
        mov esi, 246
        jmp cmm_LBB4_5
cmm_LBB4_4:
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
        lea rcx, [cmm_L_str_7]
        push 34
        pop rdi
        mov esi, 248
        mov edx, 15330802
        call draw_text
        lea rcx, [cmm_L_str_8]
        mov edi, 220
        mov esi, 248
        mov edx, 15330802
        call draw_text
        lea rcx, [cmm_L_str_9]
        mov edi, 406
        mov esi, 248
cmm_LBB4_5:
        mov edx, 15330802
cmm_LBB4_6:
        call draw_text
        mov rcx, qword[message]
        test rcx, rcx
        je cmm_LBB4_8
        push 30
        pop rdi
        mov esi, 293
        mov edx, 11397364
        call draw_text
cmm_LBB4_8:
        add rsp, 8
        pop rbx
        pop rbp
        jmp present_canvas
GetNewSizeDisk:
        push rbp
        mov rbp, rsp
        mov dword[new_disk_size], 64
        or dword[digits], -1
        mov dword[mode], 1
        pop rbp
        ret
AddDisk:
        mov edx, dword[new_disk_size]
        lea eax, [rdx - 1025]
        cmp eax, -992
        jae cmm_LBB6_2
        lea rax, [cmm_L_str_10]
        jmp cmm_LBB6_3
cmm_LBB6_2:
        push rbp
        mov rbp, rsp
        and dword[mode], 0
        mov esi, dword[selected]
        push 2
        pop rdi
        call disk_call
        test rax, rax
        lea rcx, [cmm_L_str_11]
        lea rax, [failure]
        cmove rax, rcx
        pop rbp
cmm_LBB6_3:
        mov qword[message], rax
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
        lea rcx, [cmm_L_str_13]
        lea rdx, [failure]
        cmove rdx, rcx
        cmp rax, -12
        lea rax, [cmm_L_str_12]
        cmovne rax, rdx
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
        lea rdi, [cmm_L_str_14]
        call spawn_checked
        test rax, rax
        jns cmm_LBB8_2
        lea rax, [failure]
        mov qword[message], rax
cmm_LBB8_2:
        pop rbp
        ret
EditSize:
        cmp edi, 14
        je cmm_LBB9_3
        cmp edi, 28
        jne cmm_LBB9_8
        push rbp
        mov rbp, rsp
        call AddDisk
        push 1
        pop rax
        pop rbp
        ret
cmm_LBB9_3:
        mov ecx, dword[digits]
        test ecx, ecx
        je cmm_LBB9_4
        js cmm_LBB9_6
        mov eax, dword[new_disk_size]
        push 10
        pop rsi
        cdq
        idiv esi
        mov dword[new_disk_size], eax
        dec ecx
        mov dword[digits], ecx
        jmp cmm_LBB9_10
cmm_LBB9_8:
        lea eax, [rsi - 58]
        cmp eax, -10
        setb cl
        mov eax, dword[digits]
        cmp eax, 4
        sete dl
        or dl, cl
        je cmm_LBB9_9
cmm_LBB9_4:
        xor eax, eax
        ret
cmm_LBB9_9:
        imul ecx, dword[new_disk_size], 10
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        cmovs ecx, edx
        inc eax
        add ecx, esi
        add ecx, -48
        mov dword[new_disk_size], ecx
        mov dword[digits], eax
        jmp cmm_LBB9_10
cmm_LBB9_6:
        and dword[new_disk_size], 0
        and dword[digits], 0
cmm_LBB9_10:
        push 1
        pop rax
        ret
DiskAction:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call GetDisks
        mov cl, byte[selected]
        push 1
        pop rdx
        shl edx, cl
        and edx, eax
        and qword[message], 0
        cmp ebx, 60
        jne cmm_LBB10_4
        test edx, edx
        je cmm_LBB10_7
        lea rax, [cmm_L_str_15]
        jmp cmm_LBB10_3
cmm_LBB10_4:
        test edx, edx
        je cmm_LBB10_8
        cmp ebx, 28
        jne cmm_LBB10_9
        call OpenTmpDisk
        jmp cmm_LBB10_10
cmm_LBB10_7:
        mov dword[new_disk_size], 64
        or dword[digits], -1
        mov dword[mode], 1
        jmp cmm_LBB10_10
cmm_LBB10_8:
        lea rax, [cmm_L_str_16]
cmm_LBB10_3:
        mov qword[message], rax
        jmp cmm_LBB10_10
cmm_LBB10_9:
        mov dword[mode], 2
cmm_LBB10_10:
        push 1
        pop rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
MousePress:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[mode], 0
        jne cmm_LBB11_13
        movzx ecx, di
        lea edx, [rdi - 2490368]
        cmp edx, 12451840
        setb sil
        lea edx, [rcx - 24]
        cmp edx, 592
        setb r8b
        and r8b, sil
        cmp r8b, 1
        jne cmm_LBB11_3
        shr edi, 16
        add edi, -38
        push 19
        pop rcx
        mov eax, edi
        xor edx, edx
        div ecx
        mov dword[selected], eax
        and qword[message], 0
        jmp cmm_LBB11_12
cmm_LBB11_3:
        add edi, -17563648
        cmp edi, -1572864
        jb cmm_LBB11_13
        cmp edx, 169
        ja cmm_LBB11_7
        push 60
        jmp cmm_LBB11_6
cmm_LBB11_7:
        lea edx, [rcx - 210]
        cmp edx, 169
        ja cmm_LBB11_9
        push 28
cmm_LBB11_6:
        pop rdi
cmm_LBB11_11:
        call DiskAction
cmm_LBB11_12:
        push 1
        pop rax
cmm_LBB11_13:
        pop rbp
        ret
cmm_LBB11_9:
        add ecx, -396
        cmp ecx, 169
        ja cmm_LBB11_13
        mov edi, 339
        jmp cmm_LBB11_11
KeyPress:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ecx, edi
        xor eax, eax
        test cx, cx
        js cmm_LBB12_27
        mov edi, ecx
        shr edi, 8
        mov edx, dword[mode]
        cmp edi, 1
        jne cmm_LBB12_5
        test edx, edx
        je cmm_LBB12_8
        and dword[mode], 0
        and qword[message], 0
        jmp cmm_LBB12_4
cmm_LBB12_5:
        cmp edx, 2
        je cmm_LBB12_10
        cmp edx, 1
        jne cmm_LBB12_12
        movzx esi, cl
        add rsp, 8
        pop rbx
        pop rbp
        jmp EditSize
cmm_LBB12_8:
        push -1
        jmp cmm_LBB12_9
cmm_LBB12_10:
        cmp edi, 28
        jne cmm_LBB12_27
        call DelDisk
cmm_LBB12_4:
        push 1
cmm_LBB12_9:
        pop rax
cmm_LBB12_27:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB12_12:
        push 1
        pop rbx
        cmp edi, 28
        je cmm_LBB12_21
        cmp edi, 60
        je cmm_LBB12_21
        cmp edi, 63
        je cmm_LBB12_26
        cmp edi, 65
        je cmm_LBB12_22
        cmp edi, 339
        je cmm_LBB12_21
        cmp edi, 336
        je cmm_LBB12_23
        cmp edi, 328
        jne cmm_LBB12_27
        mov ecx, dword[selected]
        test ecx, ecx
        je cmm_LBB12_27
        dec ecx
        jmp cmm_LBB12_25
cmm_LBB12_21:
        call DiskAction
        jmp cmm_LBB12_26
cmm_LBB12_22:
        lea rdi, [cmm_L_str_17]
        xor esi, esi
        call spawn_checked
        sar rax, 63
        lea rcx, [failure]
        and rcx, rax
        mov qword[message], rcx
        jmp cmm_LBB12_26
cmm_LBB12_23:
        mov ecx, dword[selected]
        cmp ecx, 8
        jg cmm_LBB12_27
        inc ecx
cmm_LBB12_25:
        mov dword[selected], ecx
        and qword[message], 0
cmm_LBB12_26:
        mov eax, ebx
        jmp cmm_LBB12_27
Main_Window:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        mov eax, ebx
cmm_LBB13_1:
        test eax, eax
        je cmm_LBB13_3
        call DrawWindowContent
cmm_LBB13_3:
        call wait_input
        mov ecx, eax
        bt eax, 11
        mov eax, ebx
        jb cmm_LBB13_8
        test cl, 1
        jne cmm_LBB13_5
        xor eax, eax
        test cl, 2
        je cmm_LBB13_8
        call click_event
        mov edi, eax
        call MousePress
        jmp cmm_LBB13_8
cmm_LBB13_5:
        call key_event
        mov edi, eax
        call KeyPress
cmm_LBB13_8:
        test eax, eax
        jns cmm_LBB13_1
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
        jb cmm_LBB14_18
        add r14d, -48
        movzx eax, byte[rdi]
        or eax, 32
        cmp eax, 97
        je cmm_LBB14_5
        cmp eax, 100
        jne cmm_LBB14_18
        cmp byte[rdi + 2], 0
        jne cmm_LBB14_18
        push 3
        pop rdi
        mov esi, r14d
        xor edx, edx
        jmp cmm_LBB14_10
cmm_LBB14_5:
        mov al, byte[rdi + 2]
        test al, al
        je cmm_LBB14_6
        and al, -33
        cmp al, 83
        jne cmm_LBB14_18
        mov al, byte[rdi + 3]
        test al, al
        je cmm_LBB14_18
        add rdi, 4
        xor edx, edx
cmm_LBB14_15:
        test al, al
        je cmm_LBB14_8
        lea ecx, [rax - 58]
        cmp cl, -10
        jb cmm_LBB14_18
        movzx eax, al
        imul edx, edx, 10
        add edx, eax
        cmp edx, 1072
        jg cmm_LBB14_18
        add edx, -48
        mov al, byte[rdi]
        inc rdi
        jmp cmm_LBB14_15
cmm_LBB14_6:
        call free_bytes
        mov rcx, rax
        mov esi, 5242880
        xor edx, edx
        div rsi
        shr rcx, 20
        mov edx, 1024
        cmp rcx, 5124
        ja cmm_LBB14_9
        mov edx, eax
cmm_LBB14_8:
        cmp edx, 33
        jl cmm_LBB14_18
cmm_LBB14_9:
        push 2
        pop rdi
        mov esi, r14d
cmm_LBB14_10:
        call disk_call
        xor ebx, ebx
        test rax, rax
        setne bl
cmm_LBB14_18:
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
        lea rax, [cmm_L_str_20]
        lea rcx, [cmm_L_str_19]
        cmove rcx, rax
        cmp ebx, 2
        lea rdx, [cmm_L_str_18]
        cmovne rdx, rcx
        xor eax, eax
cmm_LBB15_3:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne cmm_LBB15_3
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
cmm_L_str:
        db 77,105,66,0
cmm_L_str_1:
        db 65,118,97,105,108,97,98,108,101,32,115,108,111,116,0
cmm_L_str_2:
        db 84,101,109,112,111,114,97,114,121,32,70,65,84,51,50,32,118,111,108,117,109,101,115,0
cmm_L_str_3:
        db 70,55,32,68,105,115,107,32,105,109,97,103,101,115,0
cmm_L_str_4:
        db 83,105,122,101,32,105,110,32,77,105,66,32,40,51,51,45,49,48,50,52,41,0
cmm_L_str_5:
        db 69,110,116,101,114,32,67,114,101,97,116,101,32,32,32,69,115,99,32,67,97,110,99,101,108,0
cmm_L_str_6:
        db 82,101,109,111,118,101,32,116,101,109,112,111,114,97,114,121,32,118,111,108,117,109,101,32,97,110,100,32,105,116,115,32,102,105,108,101,115,63,32,32,69,110,116,101,114,32,89,101,115,32,32,69,115,99,32,78,111,0
cmm_L_str_7:
        db 70,50,32,67,114,101,97,116,101,0
cmm_L_str_8:
        db 69,110,116,101,114,32,79,112,101,110,0
cmm_L_str_9:
        db 68,101,108,32,82,101,109,111,118,101,0
        align 16
failure:
        db 67,111,117,108,100,32,110,111,116,32,99,111,109,112,108,101,116,101,32,116,104,101,32,111,112,101,114,97,116,105,111,110,46,0
cmm_L_str_10:
        db 69,110,116,101,114,32,97,32,115,105,122,101,32,98,101,116,119,101,101,110,32,51,51,32,97,110,100,32,49,48,50,52,32,77,105,66,46,0
cmm_L_str_11:
        db 86,111,108,117,109,101,32,99,114,101,97,116,101,100,46,0
cmm_L_str_12:
        db 67,108,111,115,101,32,102,105,108,101,115,32,97,110,100,32,102,105,110,105,115,104,32,119,114,105,116,101,115,32,111,110,32,116,104,105,115,32,118,111,108,117,109,101,32,102,105,114,115,116,46,0
cmm_L_str_13:
        db 86,111,108,117,109,101,32,114,101,109,111,118,101,100,46,0
cmm_L_str_14:
        db 47,80,82,79,71,82,65,77,83,47,70,73,76,69,83,46,66,73,78,0
cmm_L_str_15:
        db 84,104,105,115,32,100,105,115,107,32,115,108,111,116,32,105,115,32,97,108,114,101,97,100,121,32,105,110,32,117,115,101,46,0
cmm_L_str_16:
        db 84,104,105,115,32,100,105,115,107,32,115,108,111,116,32,105,115,32,101,109,112,116,121,46,0
cmm_L_str_17:
        db 47,80,82,79,71,82,65,77,83,47,86,73,82,84,68,73,83,75,46,66,73,78,0
cmm_L_str_18:
        db 85,115,97,103,101,58,32,116,109,112,100,105,115,107,32,97,78,91,115,77,105,66,93,32,124,32,100,78,10,0
cmm_L_str_19:
        db 84,109,112,68,105,115,107,32,111,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,10,0
cmm_L_str_20:
        db 84,109,112,68,105,115,107,32,111,112,101,114,97,116,105,111,110,32,99,111,109,112,108,101,116,101,100,32,115,117,99,99,101,115,115,102,117,108,108,121,10,0
align 16
cmm_initial:
        tmp_path = cmm_rw + ($ - cmm_initial)
        db 47,116,109,112,35,47,0,0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
selected:
        dd 0
        align 4
mode:
        dd 0
        align 4
new_disk_size:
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
