; Generated native x86-64 assembly.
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
cmm_LBB0_1:
        cmp eax, 65535
        ja cmm_LBB0_12
        mov rdi, r14
        mov rsi, r15
        call dl_copy
        test eax, eax
        je cmm_LBB0_12
        lea ecx, [rax - 1]
        cmp byte[r14 + rcx], 47
        je cmm_LBB0_5
        mov ecx, eax
        inc eax
        mov byte[r14 + rcx], 47
cmm_LBB0_5:
        cmp eax, 4094
        ja cmm_LBB0_12
        mov edi, eax
        add rdi, r14
        mov edx, dword[r13]
        mov ecx, 4095
        sub ecx, eax
        mov rsi, r12
        call dl_copy_leaf
        test eax, eax
        je cmm_LBB0_12
        mov rdi, r14
        call dl_stat
        test rax, rax
        jne cmm_LBB0_8
        mov eax, dword[r13]
        inc eax
        mov dword[r13], eax
        jmp cmm_LBB0_1
cmm_LBB0_8:
        cmp rax, -3
        jne cmm_LBB0_11
        xor ebx, ebx
        jmp cmm_LBB0_12
cmm_LBB0_11:
        mov rbx, rax
cmm_LBB0_12:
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
        lea rax, [speed_test]
        cmp byte[rax], 0
        je cmm_LBB1_3
        call dl_refresh_deadline
        lea rcx, [start_ticks]
        mov qword[rcx], rax
        xor eax, eax
cmm_LBB1_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB1_3:
        lea rax, [attempt]
        and dword[rax], 0
        lea rax, [explicit_path]
        cmp byte[rax], 0
        je cmm_LBB1_5
        lea rbx, [destination]
        lea rsi, [explicit_path]
        mov rdi, rbx
        call dl_copy
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
cmm_LBB1_9:
        add rsp, 8
        pop rbx
        pop rbp
        jmp dl_mutate
cmm_LBB1_5:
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
        je cmm_LBB1_6
        call ChooseFreeName
        test rax, rax
        jne cmm_LBB1_2
        lea rsi, [destination]
        push 6
        pop rdi
        push 1
        pop rdx
        jmp cmm_LBB1_9
cmm_LBB1_6:
        push -4
        pop rax
        jmp cmm_LBB1_2
OutputWrite:
        push rbp
        mov rbp, rsp
        lea rax, [speed_test]
        cmp byte[rax], 0
        je cmm_LBB2_2
        xor eax, eax
        pop rbp
        ret
cmm_LBB2_2:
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
        je cmm_LBB3_2
        xor eax, eax
        pop rbp
        ret
cmm_LBB3_2:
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
        push r12
        push rbx
        lea rax, [speed_test]
        cmp byte[rax], 0
        je cmm_LBB4_1
        call dl_refresh_deadline
        lea rcx, [speed_ticks]
        mov qword[rcx], rax
        xor eax, eax
        jmp cmm_LBB4_5
cmm_LBB4_1:
        push 8
        pop rdi
        lea rbx, [destination]
        lea r14, [explicit_path]
        lea r15, [attempt]
        push 11
        pop r12
cmm_LBB4_2:
        mov rsi, rbx
        xor edx, edx
        call dl_mutate
        cmp rax, -4
        jne cmm_LBB4_5
        cmp byte[r14], 0
        jne cmm_LBB4_5
        inc dword[r15]
        call ChooseFreeName
        mov edi, r12d
        test rax, rax
        je cmm_LBB4_2
cmm_LBB4_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
Prefix:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
cmm_LBB5_1:
        mov dl, byte[rsi + rcx]
        test dl, dl
        je cmm_LBB5_4
        cmp byte[rdi + rcx], dl
        lea rcx, [rcx + 1]
        je cmm_LBB5_1
        xor eax, eax
cmm_LBB5_4:
        pop rbp
        ret
HandleParam:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [cmm_L_str]
        call Prefix
        test eax, eax
        je cmm_LBB6_5
        movzx eax, byte[rbx + 5]
        test al, -33
        jne cmm_LBB6_5
        lea rcx, [speed_test]
        mov byte[rcx], 1
        test al, al
        je cmm_LBB6_4
        cmp byte[rbx + 6], 0
        jne cmm_LBB6_9
cmm_LBB6_4:
        lea rbx, [speed_url]
        jmp cmm_LBB6_19
cmm_LBB6_5:
        lea rsi, [cmm_L_str_1]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB6_7
        add rbx, 4
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp dl_relay_argument
cmm_LBB6_7:
        lea rsi, [cmm_L_str_2]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB6_10
        lea rax, [autoclose]
        mov cl, 1
        mov byte[rax], cl
        lea rax, [silent]
        mov byte[rax], cl
        jmp cmm_LBB6_12
cmm_LBB6_9:
        add rbx, 6
        jmp cmm_LBB6_19
cmm_LBB6_10:
        lea rsi, [cmm_L_str_3]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB6_13
        lea rax, [autoclose]
        mov byte[rax], 1
cmm_LBB6_12:
        add rbx, 3
cmm_LBB6_19:
        inc rbx
        lea rax, [url]
        mov ecx, 4095
cmm_LBB6_20:
        movzx edx, byte[rbx - 1]
        test edx, edx
        je cmm_LBB6_24
        cmp edx, 124
        je cmm_LBB6_24
        sub rcx, 1
        jb cmm_LBB6_26
        mov byte[rax], dl
        inc rax
        inc rbx
        jmp cmm_LBB6_20
cmm_LBB6_24:
        mov byte[rax], 0
        cmp byte[rbx - 1], 0
        je cmm_LBB6_27
        lea rdi, [explicit_path]
        mov rsi, rbx
        call dl_copy
        mov eax, eax
        cmp byte[rbx + rax], 0
        je cmm_LBB6_27
cmm_LBB6_26:
        xor eax, eax
        jmp cmm_LBB6_28
cmm_LBB6_27:
        push 1
        pop rax
cmm_LBB6_28:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB6_13:
        lea rsi, [cmm_L_str_4]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB6_15
        lea rax, [open_after]
        mov cl, 1
        mov byte[rax], cl
        lea rax, [autoclose]
        mov byte[rax], cl
        jmp cmm_LBB6_18
cmm_LBB6_15:
        lea rsi, [cmm_L_str_5]
        mov rdi, rbx
        call Prefix
        test eax, eax
        jne cmm_LBB6_17
        lea rsi, [cmm_L_str_6]
        mov rdi, rbx
        call Prefix
        test eax, eax
        je cmm_LBB6_19
cmm_LBB6_17:
        lea rax, [autoclose]
        mov byte[rax], 1
        mov al, byte[rbx + 2]
        lea rcx, [image_action]
        mov byte[rcx], al
cmm_LBB6_18:
        add rbx, 4
        jmp cmm_LBB6_19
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
DrawWindow:
        push rbp
        mov rbp, rsp
        lea rax, [silent]
        cmp byte[rax], 0
        je cmm_LBB8_2
        pop rbp
        ret
cmm_LBB8_2:
        pop rbp
        jmp dl_paint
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
        jne cmm_LBB12_8
        cmp eax, 2
        sete cl
        lea rax, [image_action]
        mov al, byte[rax]
        cmp al, 105
        sete dl
        or dl, cl
        cmp dl, 1
        jne cmm_LBB12_4
        call dl_view_image
        cmp dword[rbx], 2
        jne cmm_LBB12_7
        xor edi, edi
        call DlExit
        jmp cmm_LBB12_7
cmm_LBB12_4:
        test al, al
        jne cmm_LBB12_7
        call dl_unpack
        lea rax, [open_after]
        cmp byte[rax], 0
        je cmm_LBB12_7
        call dl_open
cmm_LBB12_7:
        lea rax, [autoclose]
        cmp byte[rax], 0
        je cmm_LBB12_8
        xor edi, edi
        add rsp, 8
        pop rbx
        pop rbp
        jmp DlExit
cmm_LBB12_8:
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
        jne cmm_LBB13_3
        lea rcx, [silent]
        cmp byte[rcx], 0
        je cmm_LBB13_3
        push 1
        pop rdi
        call DlExit
        mov eax, dword[rbx]
cmm_LBB13_3:
        cmp eax, 5
        jne cmm_LBB13_5
        call CompleteDownload
cmm_LBB13_5:
        add rsp, 8
        pop rbx
        pop rbp
        jmp DrawWindow
StartDownloading:
        lea rax, [phase]
        mov eax, dword[rax]
        add eax, -5
        cmp eax, -4
        ja cmm_LBB14_8
        push rbp
        mov rbp, rsp
        lea rax, [relay_kind]
        and dword[rax], 0
        call dl_parse_url
        test eax, eax
        je cmm_LBB14_3
        call dl_refresh_deadline
        lea rcx, [start_ticks]
        mov qword[rcx], rax
        call dl_begin
        jmp cmm_LBB14_7
cmm_LBB14_8:
        ret
cmm_LBB14_3:
        call dl_scheme
        cmp eax, 2
        jne cmm_LBB14_6
        lea rax, [proxy_address]
        cmp byte[rax], 0
        je cmm_LBB14_5
cmm_LBB14_6:
        call dl_http_error
cmm_LBB14_7:
        pop rbp
        jmp DownloadResult
cmm_LBB14_5:
        lea rdi, [proxy_missing]
        call dl_fail
        jmp cmm_LBB14_7
MonitorProgress:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        lea rbx, [phase]
        mov eax, dword[rbx]
        add eax, -5
        cmp eax, -3
        jae cmm_LBB15_1
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB15_1:
        lea rax, [relay_reader]
        cmp qword[rax], 0
        je cmm_LBB15_2
        call dl_relay_pump
cmm_LBB15_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp DownloadResult
cmm_LBB15_2:
        push 33
        pop r14
        lea r15, [total_read]
cmm_LBB15_3:
        dec r14d
        je cmm_LBB15_6
        mov r12, qword[r15]
        call dl_advance
        cmp dword[rbx], 4
        jne cmm_LBB15_6
        cmp qword[r15], r12
        jne cmm_LBB15_3
        jmp cmm_LBB15_6
ProcessButtonClick:
        push rbp
        mov rbp, rsp
        cmp edi, 7
        je cmm_LBB16_11
        cmp edi, 2
        je cmm_LBB16_17
        cmp edi, 3
        je cmm_LBB16_15
        cmp edi, 4
        je cmm_LBB16_8
        cmp edi, 5
        je cmm_LBB16_10
        cmp edi, 6
        je cmm_LBB16_9
        cmp edi, 1
        jne cmm_LBB16_14
        xor edi, edi
        pop rbp
        jmp DlExit
cmm_LBB16_8:
        pop rbp
        jmp dl_folder
cmm_LBB16_9:
        lea rax, [explicit_path]
        mov byte[rax], 0
        lea rdi, [url]
        lea rsi, [http_prefix]
        call dl_copy
        jmp cmm_LBB16_16
cmm_LBB16_10:
        pop rbp
        jmp dl_open
cmm_LBB16_11:
        lea rax, [phase]
        cmp dword[rax], 0
        jne cmm_LBB16_18
        lea rax, [speed_test]
        cmp byte[rax], 0
        jne cmm_LBB16_18
        lea rax, [control_down]
        mov byte[rax], 0
        pop rbp
        jmp dl_browse
cmm_LBB16_14:
        pop rbp
        ret
cmm_LBB16_15:
        call StopDownloading
cmm_LBB16_16:
        pop rbp
        jmp InitDownload
cmm_LBB16_17:
        pop rbp
        jmp StartDownloading
cmm_LBB16_18:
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
        jne cmm_LBB17_2
cmm_LBB17_1:
        pop rbp
        jmp MonitorProgress
cmm_LBB17_2:
        lea rdx, [phase]
        mov esi, dword[rdx]
        cmp ecx, 1
        jne cmm_LBB17_4
        add esi, -5
        xor eax, eax
        cmp esi, -3
        setae al
        lea edi, [2*rax + 1]
cmm_LBB17_17:
        pop rbp
        jmp ProcessButtonClick
cmm_LBB17_4:
        test esi, esi
        je cmm_LBB17_10
        cmp esi, 6
        je cmm_LBB17_10
        cmp esi, 5
        jne cmm_LBB17_1
        cmp ecx, 49
        je cmm_LBB17_15
        cmp ecx, 28
        jne cmm_LBB17_18
        lea rax, [speed_test]
        xor ecx, ecx
        cmp byte[rax], 0
        sete cl
        lea edi, [rcx + 2*rcx]
        add edi, 2
        jmp cmm_LBB17_17
cmm_LBB17_10:
        cmp ecx, 28
        je cmm_LBB17_13
        cmp ecx, 61
        jne cmm_LBB17_14
        push 7
        jmp cmm_LBB17_16
cmm_LBB17_13:
        pop rbp
        jmp StartDownloading
cmm_LBB17_14:
        and dword[rdx], 0
        mov rdi, rax
        call dl_edit
        pop rbp
        jmp DrawWindow
cmm_LBB17_15:
        push 6
cmm_LBB17_16:
        pop rdi
        jmp cmm_LBB17_17
cmm_LBB17_18:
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
        jne cmm_LBB18_2
        shr edi, 3
        call dl_position
        lea rcx, [cursor]
        mov dword[rcx], eax
        lea rax, [select_all]
        mov byte[rax], 0
cmm_LBB18_13:
        pop rbp
        jmp DrawWindow
cmm_LBB18_2:
        lea r8d, [rax - 102]
        lea rsi, [speed_test]
        mov sil, byte[rsi]
        cmp r8d, 24
        ja cmm_LBB18_6
        cmp edx, 5
        setne r8b
        test sil, sil
        setne r9b
        or r9b, r8b
        je cmm_LBB18_10
        add ecx, -189
        cmp ecx, 148
        ja cmm_LBB18_6
        add edx, -5
        cmp edx, -3
        push 3
        pop rdi
        sbb edi, 0
        jmp cmm_LBB18_19
cmm_LBB18_6:
        cmp eax, 145
        setge cl
        test sil, sil
        sete sil
        test edx, edx
        sete dl
        and dl, sil
        and dl, cl
        cmp dl, 1
        jne cmm_LBB18_9
        cmp eax, 167
        ja cmm_LBB18_12
        push 7
cmm_LBB18_18:
        pop rdi
cmm_LBB18_19:
        pop rbp
        jmp ProcessButtonClick
cmm_LBB18_9:
        pop rbp
        jmp MonitorProgress
cmm_LBB18_10:
        cmp edi, 148
        ja cmm_LBB18_14
        pop rbp
        jmp dl_open
cmm_LBB18_12:
        lea rax, [autoclose]
        xor byte[rax], 1
        jmp cmm_LBB18_13
cmm_LBB18_14:
        lea eax, [rcx - 189]
        cmp eax, 148
        ja cmm_LBB18_16
        pop rbp
        jmp dl_folder
cmm_LBB18_16:
        add ecx, -363
        cmp ecx, 148
        ja cmm_LBB18_20
        push 6
        jmp cmm_LBB18_18
cmm_LBB18_20:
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
        je cmm_LBB19_1
        lea rax, [relay_reader]
        cmp qword[rax], 0
        je cmm_LBB19_4
        call dl_relay_begin
        lea rcx, [start_ticks]
        mov qword[rcx], rax
        call DrawWindow
        jmp cmm_LBB19_7
cmm_LBB19_1:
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
        jmp cmm_LBB19_7
cmm_LBB19_4:
        lea rax, [url]
        cmp byte[rax], 0
        je cmm_LBB19_6
        call dl_sync_field
        call StartDownloading
        jmp cmm_LBB19_7
cmm_LBB19_6:
        push 6
        pop rdi
        call ProcessButtonClick
cmm_LBB19_7:
        lea r15, [dialog_pid]
        lea r12, [phase]
        lea r13, [relay_reader]
        push 2
        pop rbx
        lea r14, [dialog_path]
cmm_LBB19_8:
        cmp qword[r15], 0
        je cmm_LBB19_12
        call dl_poll_dialog
        test eax, eax
        je cmm_LBB19_11
        lea rdi, [save_dir]
        mov rsi, r14
        call dl_copy
        lea rax, [explicit_path]
        mov byte[rax], 0
        call DrawWindow
        jmp cmm_LBB19_8
cmm_LBB19_11:
        cmp qword[r15], 0
        jne cmm_LBB19_14
cmm_LBB19_12:
        mov eax, dword[r12]
        add eax, -5
        cmp eax, -4
        ja cmm_LBB19_14
        mov rdx, qword[r13]
        push -1
        pop rsi
        push 3
        pop rdi
        jmp cmm_LBB19_16
cmm_LBB19_14:
        mov rdx, qword[r13]
        mov edi, 131
        mov rsi, rbx
        test rdx, rdx
        jne cmm_LBB19_16
        xor edi, edi
        cmp dword[r12], 4
        sete dil
        shl edi, 21
        or edi, 3
        xor edx, edx
        mov rsi, rbx
cmm_LBB19_16:
        call dl_wait
        test rax, rax
        js cmm_LBB19_17
        test al, 1
        jne cmm_LBB19_19
        test al, 2
        jne cmm_LBB19_21
cmm_LBB19_17:
        call MonitorProgress
        jmp cmm_LBB19_8
cmm_LBB19_19:
        call ProcessKeyPress
        jmp cmm_LBB19_8
cmm_LBB19_21:
        call ProcessMouse
        jmp cmm_LBB19_8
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
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
