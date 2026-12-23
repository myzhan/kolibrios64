; Generated native x86-64 assembly.
InvisibleTimedOut:
        lea rax, [silent]
        cmp byte[rax], 0
        je cmm_LBB0_1
        push rbp
        mov rbp, rsp
        call dl_ticks
        mov rcx, rax
        lea rax, [start_ticks]
        sub rcx, qword[rax]
        xor eax, eax
        cmp rcx, 2501
        setae al
        pop rbp
        ret
cmm_LBB0_1:
        xor eax, eax
        ret
ResetDownloadSpeed:
        push rbp
        mov rbp, rsp
        and qword[netdata_received], 0
        mov qword[speed_time], rdi
        and qword[speed], 0
        pop rbp
        ret
CalculateDownloadSpeed:
        mov rdx, rsi
        sub rdx, qword[speed_time]
        cmp rdx, 200
        jb cmm_LBB2_2
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        sub rdi, qword[netdata_received]
        push 100
        pop rsi
        call dl_scale
        shr rax, 10
        mov qword[speed], rax
        mov qword[speed_time], r14
        mov qword[netdata_received], rbx
        pop rbx
        pop r14
        pop rbp
cmm_LBB2_2:
        ret
dl_copy_leaf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 11
        test edx, edx
        je cmm_LBB3_21
        mov eax, edx
        mov byte[rbp - 41], 95
        push 10
        pop r11
        push 1
        pop r10
        mov r9d, 254
        mov r8d, r11d
cmm_LBB3_2:
        test eax, eax
        je cmm_LBB3_4
        xor edx, edx
        div r11d
        or dl, 48
        dec r8d
        lea ebx, [r9 - 245]
        mov byte[rbp + rbx - 51], dl
        inc r10d
        dec r9d
        jmp cmm_LBB3_2
cmm_LBB3_4:
        sub ecx, r10d
        jbe cmm_LBB3_19
        xor edx, edx
cmm_LBB3_6:
        mov eax, edx
        inc edx
        cmp byte[rsi + rax], 0
        jne cmm_LBB3_6
        lea ebx, [rdx - 1]
        push 1
        pop r10
cmm_LBB3_8:
        mov r11d, ebx
        mov eax, ebx
        test ebx, ebx
        je cmm_LBB3_15
        lea r14, [rax - 1]
        lea r15d, [r11 - 1]
        xor r13d, r13d
cmm_LBB3_10:
        mov rbx, r13
        mov r12d, r15d
        add r12d, ebx
        je cmm_LBB3_11
        lea r12, [r14 + rbx]
        mov r12d, r12d
        mov r12b, byte[rsi + r12]
        lea r13, [rbx - 1]
        cmp r12b, -64
        jl cmm_LBB3_10
        jmp cmm_LBB3_13
cmm_LBB3_11:
        mov r12b, byte[rsi]
cmm_LBB3_13:
        cmp r12b, -16
        mov r14d, r10d
        sbb r14d, -1
        mov r15d, edx
        sub r15d, r11d
        sub r15d, ebx
        sub r9d, r14d
        setb r14b
        cmp r15d, ecx
        ja cmm_LBB3_15
        add ebx, r11d
        dec ebx
        test r14b, r14b
        je cmm_LBB3_8
cmm_LBB3_15:
        inc r11d
        cmp r11d, edx
        jne cmm_LBB3_16
cmm_LBB3_19:
        xor eax, eax
        jmp cmm_LBB3_26
cmm_LBB3_16:
        mov edx, r8d
cmm_LBB3_17:
        cmp rdx, 10
        ja cmm_LBB3_20
        mov r8b, byte[rbp + rdx - 51]
        inc rdx
        mov byte[rdi], r8b
        inc rdi
        jmp cmm_LBB3_17
cmm_LBB3_20:
        add rsi, rax
cmm_LBB3_21:
        mov ecx, ecx
        xor eax, eax
cmm_LBB3_22:
        cmp rcx, rax
        je cmm_LBB3_25
        mov dl, byte[rsi + rax]
        test dl, dl
        je cmm_LBB3_24
        mov byte[rdi + rax], dl
        inc rax
        jmp cmm_LBB3_22
cmm_LBB3_24:
        mov rcx, rax
cmm_LBB3_25:
        mov byte[rdi + rcx], 0
        xor eax, eax
        cmp byte[rsi + rcx], 0
        sete al
cmm_LBB3_26:
        add rsp, 11
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ChooseFreeName:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r13, [attempt]
        mov eax, dword[r13]
        push -4
        pop rbx
        lea r14, [destination]
        lea r15, [save_dir]
        lea r12, [leaf_name]
cmm_LBB4_1:
        cmp eax, 65535
        ja cmm_LBB4_14
        call InvisibleTimedOut
        test eax, eax
        jne cmm_LBB4_3
        mov rdi, r14
        mov rsi, r15
        call dl_copy
        test eax, eax
        je cmm_LBB4_14
        lea ecx, [rax - 1]
        cmp byte[r14 + rcx], 47
        je cmm_LBB4_7
        mov ecx, eax
        inc eax
        mov byte[r14 + rcx], 47
cmm_LBB4_7:
        cmp eax, 4094
        ja cmm_LBB4_14
        mov edi, eax
        add rdi, r14
        mov edx, dword[r13]
        mov ecx, 4095
        sub ecx, eax
        mov rsi, r12
        call dl_copy_leaf
        test eax, eax
        je cmm_LBB4_14
        mov rdi, r14
        call dl_stat
        test rax, rax
        jne cmm_LBB4_10
        mov eax, dword[r13]
        inc eax
        mov dword[r13], eax
        jmp cmm_LBB4_1
cmm_LBB4_10:
        cmp rax, -3
        jne cmm_LBB4_13
        xor ebx, ebx
        jmp cmm_LBB4_14
cmm_LBB4_3:
        push -1
        pop rbx
        jmp cmm_LBB4_14
cmm_LBB4_13:
        mov rbx, rax
cmm_LBB4_14:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
OutputBegin:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call dl_ticks
        and qword[netdata_received], 0
        and qword[speed], 0
        mov qword[speed_time], rax
        lea rax, [speed_test]
        cmp byte[rax], 0
        je cmm_LBB5_3
        call dl_refresh_deadline
        lea rcx, [start_ticks]
        mov qword[rcx], rax
        xor eax, eax
cmm_LBB5_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB5_3:
        lea rax, [attempt]
        and dword[rax], 0
        lea rax, [explicit_path]
        cmp byte[rax], 0
        je cmm_LBB5_5
        lea rbx, [destination]
        lea rsi, [explicit_path]
        mov rdi, rbx
        call dl_copy
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
cmm_LBB5_9:
        add rsp, 8
        pop rbx
        pop rbp
        jmp dl_mutate
cmm_LBB5_5:
        lea rsi, [save_dir]
        push 1
        pop rdi
        xor edx, edx
        call dl_mutate
        lea rax, [content_name]
        lea rsi, [suggested_path]
        inc rsi
        cmp byte[rax], 0
        cmovne rsi, rax
        lea rdi, [leaf_name]
        xor edx, edx
        mov ecx, 765
        call dl_copy_leaf
        test eax, eax
        je cmm_LBB5_6
        call ChooseFreeName
        test rax, rax
        jne cmm_LBB5_2
        lea rsi, [destination]
        push 6
        pop rdi
        push 1
        pop rdx
        jmp cmm_LBB5_9
cmm_LBB5_6:
        push -4
        pop rax
        jmp cmm_LBB5_2
OutputWrite:
        push rbp
        mov rbp, rsp
        lea rax, [speed_test]
        cmp byte[rax], 0
        je cmm_LBB6_2
        xor eax, eax
        pop rbp
        ret
cmm_LBB6_2:
        mov rdx, rsi
        mov rsi, rdi
        push 7
        pop rdi
        pop rbp
        jmp dl_mutate
OutputAbort:
        push rbp
        mov rbp, rsp
        lea rax, [speed_test]
        cmp byte[rax], 0
        je cmm_LBB7_2
        xor eax, eax
        pop rbp
        ret
cmm_LBB7_2:
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        pop rbp
        jmp dl_mutate
OutputCommit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rax, [speed_test]
        cmp byte[rax], 0
        je cmm_LBB8_2
        call dl_refresh_deadline
        lea rcx, [speed_ticks]
        mov qword[rcx], rax
        xor eax, eax
        jmp cmm_LBB8_9
cmm_LBB8_2:
        call InvisibleTimedOut
        push -1
        pop r14
        test eax, eax
        je cmm_LBB8_3
cmm_LBB8_8:
        mov rax, r14
cmm_LBB8_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB8_3:
        push 8
        pop rdi
        lea rbx, [destination]
        lea r15, [explicit_path]
        lea r12, [attempt]
        push 11
        pop r13
cmm_LBB8_4:
        mov rsi, rbx
        xor edx, edx
        call dl_mutate
        cmp rax, -4
        jne cmm_LBB8_9
        cmp byte[r15], 0
        jne cmm_LBB8_9
        inc dword[r12]
        call ChooseFreeName
        test rax, rax
        jne cmm_LBB8_9
        call InvisibleTimedOut
        mov edi, r13d
        test eax, eax
        je cmm_LBB8_4
        jmp cmm_LBB8_8
Prefix:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
cmm_LBB9_1:
        mov dl, byte[rsi + rcx]
        test dl, dl
        je cmm_LBB9_4
        cmp byte[rdi + rcx], dl
        lea rcx, [rcx + 1]
        je cmm_LBB9_1
        xor eax, eax
cmm_LBB9_4:
        pop rbp
        ret
HandleParam:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        lea rsi, [cmm_L_str]
        call Prefix
        test eax, eax
        je cmm_LBB10_5
        movzx eax, byte[rbx + 5]
        test al, -33
        jne cmm_LBB10_5
        lea rcx, [speed_test]
        mov byte[rcx], 1
        test al, al
        je cmm_LBB10_4
        cmp byte[rbx + 6], 0
        jne cmm_LBB10_9
cmm_LBB10_4:
        lea rbx, [speed_url]
        jmp cmm_LBB10_19
cmm_LBB10_5:
        lea rsi, [cmm_L_str_1]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB10_7
        add rbx, 4
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp dl_relay_argument
cmm_LBB10_7:
        lea rsi, [cmm_L_str_2]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB10_10
        lea rax, [autoclose]
        mov cl, 1
        mov byte[rax], cl
        lea rax, [silent]
        mov byte[rax], cl
        jmp cmm_LBB10_12
cmm_LBB10_9:
        add rbx, 6
        jmp cmm_LBB10_19
cmm_LBB10_10:
        lea rsi, [cmm_L_str_3]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB10_13
        lea rax, [autoclose]
        mov byte[rax], 1
cmm_LBB10_12:
        add rbx, 3
cmm_LBB10_19:
        inc rbx
        lea rcx, [url]
        xor eax, eax
cmm_LBB10_20:
        movzx edx, byte[rbx - 1]
        test edx, edx
        je cmm_LBB10_24
        cmp edx, 124
        je cmm_LBB10_24
        cmp rax, -4095
        je cmm_LBB10_28
        mov byte[rcx], dl
        dec rax
        inc rcx
        inc rbx
        jmp cmm_LBB10_20
cmm_LBB10_24:
        mov byte[rcx], 0
        lea rcx, [silent]
        cmp byte[rcx], 0
        sete cl
        test rax, rax
        setne al
        or al, cl
        xor r14d, r14d
        cmp al, 1
        jne cmm_LBB10_29
        cmp byte[rbx - 1], 0
        je cmm_LBB10_27
        lea rdi, [explicit_path]
        mov rsi, rbx
        call dl_copy
        mov eax, eax
        cmp byte[rbx + rax], 0
        jne cmm_LBB10_29
cmm_LBB10_27:
        push 1
        pop r14
        jmp cmm_LBB10_29
cmm_LBB10_28:
        xor r14d, r14d
cmm_LBB10_29:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB10_13:
        lea rsi, [cmm_L_str_4]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB10_15
        lea rax, [open_after]
        mov cl, 1
        mov byte[rax], cl
        lea rax, [autoclose]
        mov byte[rax], cl
        jmp cmm_LBB10_18
cmm_LBB10_15:
        lea rsi, [cmm_L_str_5]
        mov rdi, rbx
        call Prefix
        test eax, eax
        jne cmm_LBB10_17
        lea rsi, [cmm_L_str_6]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB10_19
cmm_LBB10_17:
        lea rax, [autoclose]
        mov byte[rax], 1
        mov al, byte[rbx + 2]
        lea rcx, [image_action]
        mov byte[rcx], al
cmm_LBB10_18:
        add rbx, 4
        jmp cmm_LBB10_19
Downloading:
        push rbp
        mov rbp, rsp
        lea rax, [phase]
        mov ecx, dword[rax]
        add ecx, -2
        xor eax, eax
        cmp ecx, 3
        setb al
        pop rbp
        ret
DrawProgress:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rax, [phase]
        mov eax, dword[rax]
        mov edx, 494
        cmp eax, 5
        je cmm_LBB12_1
        cmp eax, 6
        jne cmm_LBB12_5
        mov ebx, 16077651
        jmp cmm_LBB12_4
cmm_LBB12_1:
        mov ebx, 7657984
cmm_LBB12_4:
        push 16
        pop rdi
        push 53
        pop rsi
        push 15
        pop r8
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp dl_box
cmm_LBB12_5:
        test eax, eax
        setne al
        lea rcx, [has_length]
        cmp byte[rcx], 0
        setne cl
        and cl, al
        lea rax, [expected]
        mov rax, qword[rax]
        test rax, rax
        setne sil
        and sil, cl
        cmp sil, 1
        jne cmm_LBB12_8
        lea rcx, [total_read]
        mov rdi, qword[rcx]
        mov ebx, 2719741
        cmp rdi, rax
        jae cmm_LBB12_4
        mov esi, 494
        mov rdx, rax
        call dl_scale
        mov rdx, rax
        test edx, edx
        jne cmm_LBB12_4
cmm_LBB12_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
DrawStatus:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rax, [phase]
        mov eax, dword[rax]
        cmp eax, 4
        jne cmm_LBB13_1
        lea rax, [total_read]
        mov rbx, qword[rax]
        call dl_ticks
        mov rdi, rbx
        mov rsi, rax
        call CalculateDownloadSpeed
        mov rdi, qword[speed]
        lea rsi, [downloading]
        jmp cmm_LBB13_5
cmm_LBB13_1:
        lea rcx, [message]
        mov rcx, qword[rcx]
        cmp eax, 5
        jne cmm_LBB13_6
        lea rax, [speed_test]
        cmp byte[rax], 0
        je cmm_LBB13_6
        lea rax, [speed_ticks]
        mov rax, qword[rax]
        lea rcx, [start_ticks]
        sub rax, qword[rcx]
        push 1
        pop rdx
        cmovne rdx, rax
        lea rax, [total_read]
        mov rdi, qword[rax]
        push 100
        pop rsi
        call dl_scale
        shr rax, 10
        lea rsi, [speed_done]
        mov rdi, rax
cmm_LBB13_5:
        call dl_format_progress
        lea rcx, [progress_text]
cmm_LBB13_6:
        push 15
        pop rdi
        push 74
        pop rsi
        xor edx, edx
        add rsp, 8
        pop rbx
        pop rbp
        jmp dl_text
DrawWindow:
        lea rax, [silent]
        cmp byte[rax], 0
        je cmm_LBB14_1
        ret
cmm_LBB14_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call dl_paint
        call DrawProgress
        call DrawStatus
        lea r15, [speed_test]
        mov al, byte[r15]
        test al, al
        sete dl
        lea rcx, [phase]
        mov ecx, dword[rcx]
        cmp ecx, 5
        sete sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB14_3
        lea rsi, [open_button]
        push 15
        pop rdi
        call dl_button
        lea rsi, [dir_button]
        mov edi, 189
        call dl_button
        lea rsi, [new_button]
        mov edi, 363
        jmp cmm_LBB14_9
cmm_LBB14_3:
        add ecx, -5
        cmp ecx, -3
        jae cmm_LBB14_4
        test al, al
        jne cmm_LBB14_6
        lea rsi, [start_button]
        jmp cmm_LBB14_8
cmm_LBB14_4:
        lea rsi, [cancel_button]
        jmp cmm_LBB14_8
cmm_LBB14_6:
        lea rsi, [speed_button]
cmm_LBB14_8:
        mov edi, 189
cmm_LBB14_9:
        call dl_button
        lea rax, [proxy_address]
        cmp byte[rax], 0
        je cmm_LBB14_12
        call dl_scheme
        cmp eax, 2
        jne cmm_LBB14_12
        lea rcx, [proxy_label]
        push 1
        pop rsi
        mov edi, 423
        mov edx, 8995584
        call dl_text
cmm_LBB14_12:
        push 15
        pop rbx
        push 1
        pop r14
        mov edi, ebx
        mov esi, 137
        mov edx, 496
        mov ecx, 16777215
        mov r8d, r14d
        call dl_box
        mov edi, ebx
        mov esi, 138
        mov edx, 496
        mov ecx, 9474192
        mov r8d, r14d
        call dl_box
        cmp byte[r15], 0
        je cmm_LBB14_14
        lea rcx, [speed_hint]
        mov edi, ebx
        mov esi, 147
        xor edx, edx
        call dl_text
        lea rcx, [speed_keys]
        mov edi, ebx
        jmp cmm_LBB14_19
cmm_LBB14_14:
        lea rcx, [save_label]
        mov edi, ebx
        mov esi, 147
        xor edx, edx
        call dl_text
        lea rdi, [explicit_path]
        cmp byte[rdi], 0
        jne cmm_LBB14_16
        lea rdi, [save_dir]
cmm_LBB14_16:
        call dl_path
        push 14
        pop rdx
        mov edi, ebx
        mov esi, 173
        mov ecx, 8421504
        mov r8d, edx
        call dl_box
        push 16
        pop rdi
        push 12
        pop rdx
        mov esi, 174
        mov ecx, 16777215
        mov r8d, edx
        call dl_box
        lea rax, [autoclose]
        cmp byte[rax], 0
        je cmm_LBB14_18
        lea rcx, [check_text]
        push 18
        pop rdi
        mov esi, 171
        xor edx, edx
        call dl_text
cmm_LBB14_18:
        lea rcx, [auto_label]
        push 35
        pop rdi
cmm_LBB14_19:
        mov esi, 171
        xor edx, edx
        call dl_text
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp dl_present
InitDownload:
        push rbp
        mov rbp, rsp
        lea rax, [relay_kind]
        and dword[rax], 0
        call dl_sync_field
        lea rax, [phase]
        and dword[rax], 0
        lea rax, [ready_text]
        lea rcx, [message]
        mov qword[rcx], rax
        pop rbp
        jmp DrawWindow
StopDownloading:
        push rbp
        mov rbp, rsp
        call dl_relay_close
        pop rbp
        jmp dl_release
DlExit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call StopDownloading
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp dl_exit
CompleteDownload:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rax, [speed_test]
        cmp byte[rax], 0
        setne cl
        lea rbx, [relay_kind]
        mov eax, dword[rbx]
        cmp eax, 1
        sete dl
        or dl, cl
        jne cmm_LBB18_8
        cmp eax, 2
        sete cl
        lea rax, [image_action]
        mov al, byte[rax]
        cmp al, 105
        sete dl
        or dl, cl
        cmp dl, 1
        jne cmm_LBB18_4
        call dl_view_image
        cmp dword[rbx], 2
        jne cmm_LBB18_7
        xor edi, edi
        call DlExit
        jmp cmm_LBB18_7
cmm_LBB18_4:
        test al, al
        jne cmm_LBB18_7
        call dl_unpack
        lea rax, [open_after]
        cmp byte[rax], 0
        je cmm_LBB18_7
        call dl_open
cmm_LBB18_7:
        lea rax, [autoclose]
        cmp byte[rax], 0
        je cmm_LBB18_8
        xor edi, edi
        add rsp, 8
        pop rbx
        pop rbp
        jmp DlExit
cmm_LBB18_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
DownloadResult:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [phase]
        mov eax, dword[rbx]
        cmp eax, 6
        jne cmm_LBB19_3
        lea rcx, [silent]
        cmp byte[rcx], 0
        je cmm_LBB19_3
        push 1
        pop rdi
        call DlExit
        mov eax, dword[rbx]
cmm_LBB19_3:
        cmp eax, 5
        jne cmm_LBB19_5
        call CompleteDownload
cmm_LBB19_5:
        add rsp, 8
        pop rbx
        pop rbp
        jmp DrawWindow
StartDownloading:
        lea rax, [phase]
        mov eax, dword[rax]
        add eax, -5
        cmp eax, -4
        ja cmm_LBB20_8
        push rbp
        mov rbp, rsp
        lea rax, [relay_kind]
        and dword[rax], 0
        call dl_parse_url
        test eax, eax
        je cmm_LBB20_3
        call dl_refresh_deadline
        lea rcx, [start_ticks]
        mov qword[rcx], rax
        and qword[netdata_received], 0
        mov qword[speed_time], rax
        and qword[speed], 0
        call dl_begin
        jmp cmm_LBB20_7
cmm_LBB20_8:
        ret
cmm_LBB20_3:
        call dl_scheme
        cmp eax, 2
        jne cmm_LBB20_6
        lea rax, [proxy_address]
        cmp byte[rax], 0
        je cmm_LBB20_5
cmm_LBB20_6:
        call dl_http_error
cmm_LBB20_7:
        pop rbp
        jmp DownloadResult
cmm_LBB20_5:
        lea rdi, [proxy_missing]
        call dl_fail
        jmp cmm_LBB20_7
MonitorProgress:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r14, [phase]
        mov eax, dword[r14]
        add eax, -5
        cmp eax, -3
        jae cmm_LBB21_1
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB21_1:
        lea rax, [relay_reader]
        cmp qword[rax], 0
        je cmm_LBB21_2
        call dl_relay_pump
cmm_LBB21_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DownloadResult
cmm_LBB21_2:
        push 33
        pop r15
        lea r12, [total_read]
        push 1
        pop rbx
cmm_LBB21_3:
        dec r15d
        je cmm_LBB21_8
        call InvisibleTimedOut
        test eax, eax
        je cmm_LBB21_6
        mov edi, ebx
        call DlExit
cmm_LBB21_6:
        mov r13, qword[r12]
        call dl_advance
        cmp dword[r14], 4
        jne cmm_LBB21_8
        cmp qword[r12], r13
        jne cmm_LBB21_3
        jmp cmm_LBB21_8
ProcessButtonClick:
        push rbp
        mov rbp, rsp
        cmp edi, 7
        je cmm_LBB22_11
        cmp edi, 2
        je cmm_LBB22_17
        cmp edi, 3
        je cmm_LBB22_15
        cmp edi, 4
        je cmm_LBB22_8
        cmp edi, 5
        je cmm_LBB22_10
        cmp edi, 6
        je cmm_LBB22_9
        cmp edi, 1
        jne cmm_LBB22_14
        xor edi, edi
        pop rbp
        jmp DlExit
cmm_LBB22_8:
        pop rbp
        jmp dl_folder
cmm_LBB22_9:
        lea rax, [explicit_path]
        mov byte[rax], 0
        lea rdi, [url]
        lea rsi, [http_prefix]
        call dl_copy
        jmp cmm_LBB22_16
cmm_LBB22_10:
        pop rbp
        jmp dl_open
cmm_LBB22_11:
        lea rax, [phase]
        cmp dword[rax], 0
        jne cmm_LBB22_18
        lea rax, [speed_test]
        cmp byte[rax], 0
        jne cmm_LBB22_18
        lea rax, [control_down]
        mov byte[rax], 0
        pop rbp
        jmp dl_browse
cmm_LBB22_14:
        pop rbp
        ret
cmm_LBB22_15:
        call StopDownloading
cmm_LBB22_16:
        pop rbp
        jmp InitDownload
cmm_LBB22_17:
        pop rbp
        jmp StartDownloading
cmm_LBB22_18:
        pop rbp
        jmp MonitorProgress
ProcessKeyPress:
        push rbp
        mov rbp, rsp
        call dl_read_key
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test dl, dl
        setns dl
        cmp ecx, 29
        setne sil
        test dl, sil
        jne cmm_LBB23_2
cmm_LBB23_1:
        pop rbp
        jmp MonitorProgress
cmm_LBB23_2:
        lea rdx, [phase]
        mov esi, dword[rdx]
        cmp ecx, 1
        jne cmm_LBB23_4
        add esi, -5
        xor eax, eax
        cmp esi, -3
        setae al
        lea edi, [2*rax + 1]
cmm_LBB23_17:
        pop rbp
        jmp ProcessButtonClick
cmm_LBB23_4:
        test esi, esi
        je cmm_LBB23_10
        cmp esi, 6
        je cmm_LBB23_10
        cmp esi, 5
        jne cmm_LBB23_1
        cmp ecx, 49
        je cmm_LBB23_15
        cmp ecx, 28
        jne cmm_LBB23_18
        lea rax, [speed_test]
        xor ecx, ecx
        cmp byte[rax], 0
        sete cl
        lea edi, [rcx + 2*rcx]
        add edi, 2
        jmp cmm_LBB23_17
cmm_LBB23_10:
        cmp ecx, 28
        je cmm_LBB23_13
        cmp ecx, 61
        jne cmm_LBB23_14
        push 7
        jmp cmm_LBB23_16
cmm_LBB23_13:
        pop rbp
        jmp StartDownloading
cmm_LBB23_14:
        and dword[rdx], 0
        mov rdi, rax
        call dl_edit
        pop rbp
        jmp DrawWindow
cmm_LBB23_15:
        push 6
cmm_LBB23_16:
        pop rdi
        jmp cmm_LBB23_17
cmm_LBB23_18:
        pop rbp
        ret
ProcessMouse:
        push rbp
        mov rbp, rsp
        call dl_press
        movzx ecx, ax
        sar eax, 16
        lea edx, [rax - 19]
        cmp edx, 26
        setb sil
        lea rdx, [phase]
        mov edx, dword[rdx]
        cmp edx, 2
        setb r8b
        lea edi, [rcx - 15]
        cmp edi, 496
        setb r9b
        and r9b, sil
        and r9b, r8b
        cmp r9b, 1
        jne cmm_LBB24_2
        shr edi, 3
        call dl_position
        lea rcx, [cursor]
        mov dword[rcx], eax
        lea rax, [select_all]
        mov byte[rax], 0
cmm_LBB24_13:
        pop rbp
        jmp DrawWindow
cmm_LBB24_2:
        lea r8d, [rax - 102]
        lea rsi, [speed_test]
        mov sil, byte[rsi]
        cmp r8d, 24
        ja cmm_LBB24_6
        cmp edx, 5
        setne r8b
        test sil, sil
        setne r9b
        or r9b, r8b
        je cmm_LBB24_10
        add ecx, -189
        cmp ecx, 148
        ja cmm_LBB24_6
        add edx, -5
        cmp edx, -3
        push 3
        pop rdi
        sbb edi, 0
        jmp cmm_LBB24_19
cmm_LBB24_6:
        cmp eax, 145
        setge cl
        test sil, sil
        sete sil
        test edx, edx
        sete dl
        and dl, sil
        and dl, cl
        cmp dl, 1
        jne cmm_LBB24_9
        cmp eax, 167
        ja cmm_LBB24_12
        push 7
cmm_LBB24_18:
        pop rdi
cmm_LBB24_19:
        pop rbp
        jmp ProcessButtonClick
cmm_LBB24_9:
        pop rbp
        jmp MonitorProgress
cmm_LBB24_10:
        cmp edi, 148
        ja cmm_LBB24_14
        pop rbp
        jmp dl_open
cmm_LBB24_12:
        lea rax, [autoclose]
        xor byte[rax], 1
        jmp cmm_LBB24_13
cmm_LBB24_14:
        lea eax, [rcx - 189]
        cmp eax, 148
        ja cmm_LBB24_16
        pop rbp
        jmp dl_folder
cmm_LBB24_16:
        add ecx, -363
        cmp ecx, 148
        ja cmm_LBB24_20
        push 6
        jmp cmm_LBB24_18
cmm_LBB24_20:
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call dl_load_proxy
        lea rdi, [save_dir]
        lea rsi, [default_dir]
        call dl_copy
        mov rdi, rbx
        call HandleParam
        mov ebx, eax
        call dl_place
        test ebx, ebx
        je cmm_LBB25_3
        lea rax, [relay_reader]
        cmp qword[rax], 0
        je cmm_LBB25_4
        call dl_relay_begin
        lea rcx, [start_ticks]
        mov qword[rcx], rax
        and qword[netdata_received], 0
        mov qword[speed_time], rax
        and qword[speed], 0
        call DrawWindow
        jmp cmm_LBB25_7
cmm_LBB25_3:
        lea rax, [explicit_path]
        xor ecx, ecx
        mov byte[rax], cl
        lea rax, [url]
        mov byte[rax], cl
        lea rax, [argument_error]
        lea rcx, [message]
        mov qword[rcx], rax
        lea rax, [phase]
        mov dword[rax], 6
        call DownloadResult
        jmp cmm_LBB25_7
cmm_LBB25_4:
        lea rax, [url]
        cmp byte[rax], 0
        je cmm_LBB25_6
        call dl_sync_field
        call StartDownloading
        jmp cmm_LBB25_7
cmm_LBB25_6:
        push 6
        pop rdi
        call ProcessButtonClick
cmm_LBB25_7:
        lea r15, [dialog_pid]
        lea r12, [silent]
        lea r13, [phase]
        lea rbx, [relay_reader]
        lea r14, [dialog_path]
cmm_LBB25_8:
        cmp qword[r15], 0
        je cmm_LBB25_11
        call dl_poll_dialog
        test eax, eax
        je cmm_LBB25_14
        lea rdi, [save_dir]
        mov rsi, r14
        call dl_copy
        lea rax, [explicit_path]
        mov byte[rax], 0
        call DrawWindow
        jmp cmm_LBB25_8
cmm_LBB25_11:
        xor eax, eax
        cmp byte[r12], 0
        sete al
        lea edi, [rax + 2*rax]
cmm_LBB25_12:
        mov eax, dword[r13]
        add eax, -5
        cmp eax, -4
        ja cmm_LBB25_15
        mov rdx, qword[rbx]
        push -1
        jmp cmm_LBB25_17
cmm_LBB25_14:
        xor eax, eax
        cmp byte[r12], 0
        sete al
        cmp qword[r15], 0
        lea edi, [rax + 2*rax]
        je cmm_LBB25_12
cmm_LBB25_15:
        mov rdx, qword[rbx]
        test rdx, rdx
        je cmm_LBB25_18
        or edi, 128
        push 2
cmm_LBB25_17:
        pop rsi
        jmp cmm_LBB25_19
cmm_LBB25_18:
        lea eax, [rdi + 2097152]
        cmp dword[r13], 4
        cmovne eax, edi
        xor edx, edx
        push 2
        pop rsi
        mov edi, eax
cmm_LBB25_19:
        call dl_wait
        test rax, rax
        js cmm_LBB25_22
        test al, 1
        jne cmm_LBB25_23
        test al, 2
        jne cmm_LBB25_24
cmm_LBB25_22:
        call MonitorProgress
        jmp cmm_LBB25_8
cmm_LBB25_23:
        call ProcessKeyPress
        jmp cmm_LBB25_8
cmm_LBB25_24:
        call ProcessMouse
        jmp cmm_LBB25_8
cmm_L_str:
        db 45,116,101,115,116,0
cmm_L_str_1:
        db 45,119,118,32,0
cmm_L_str_2:
        db 45,105,32,0
cmm_L_str_3:
        db 45,101,32,0
cmm_L_str_4:
        db 45,101,111,32,0
cmm_L_str_5:
        db 45,101,105,32,0
cmm_L_str_6:
        db 45,101,115,32,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
speed_time:
        dq 0
        align 8
netdata_received:
        dq 0
        align 8
speed:
        dq 0
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
