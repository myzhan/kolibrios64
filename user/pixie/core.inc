; Generated native x86-64 assembly.
ItemName:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [files_mas]
        movzx eax, word[rcx + 2*rax]
        imul rax, rax, 984
        add rax, qword[buf]
        pop rbp
        ret
GetPlayingItemName:
        push rbp
        mov rbp, rsp
        mov eax, dword[current_playing_file_n]
        lea rcx, [files_mas]
        movzx eax, word[rcx + 2*rax]
        imul rax, rax, 984
        add rax, qword[buf]
        pop rbp
        ret
GetSelectedItemName:
        push rbp
        mov rbp, rsp
        mov eax, dword[list+4]
        lea rcx, [files_mas]
        movzx eax, word[rcx + 2*rax]
        imul rax, rax, 984
        add rax, qword[buf]
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
cmm_LBB3_1:
        inc eax
        cmp byte[rax + rdi], 0
        jne cmm_LBB3_1
        pop rbp
        ret
lower:
        push rbp
        mov rbp, rsp
        lea ecx, [rdi - 65]
        mov eax, edi
        or eax, 32
        cmp cl, 26
        cmovae eax, edi
        pop rbp
        ret
compare:
        push rbp
        mov rbp, rsp
cmm_LBB5_1:
        movzx ecx, byte[rdi]
        test ecx, ecx
        je cmm_LBB5_4
        lea eax, [rcx - 65]
        mov edx, ecx
        or edx, 32
        cmp al, 26
        cmovae edx, ecx
        movzx eax, byte[rsi]
        lea r8d, [rax - 65]
        mov r9d, eax
        or r9d, 32
        cmp r8b, 26
        cmovae r9d, eax
        cmp edx, r9d
        jne cmm_LBB5_4
        inc rdi
        inc rsi
        jmp cmm_LBB5_1
cmm_LBB5_4:
        lea edx, [rcx - 65]
        mov eax, ecx
        or eax, 32
        cmp dl, 26
        cmovae eax, ecx
        movzx ecx, byte[rsi]
        lea edx, [rcx - 65]
        mov esi, ecx
        or esi, 32
        cmp dl, 26
        cmovae esi, ecx
        sub eax, esi
        pop rbp
        ret
supported:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        call length
        mov ebx, eax
        add rbx, r14
        cmp eax, 4
        jb cmm_LBB6_3
        lea r15, [rbx - 4]
        lea rsi, [cmm_L_str]
        mov rdi, r15
        call compare
        push 1
        pop r14
        test eax, eax
        je cmm_LBB6_5
        lea rsi, [cmm_L_str_1]
        mov rdi, r15
        call compare
        test eax, eax
        jne cmm_LBB6_4
        jmp cmm_LBB6_5
cmm_LBB6_3:
        xor r14d, r14d
        cmp eax, 3
        jne cmm_LBB6_5
cmm_LBB6_4:
        add rbx, -3
        lea rsi, [cmm_L_str_2]
        mov rdi, rbx
        call compare
        xor r14d, r14d
        test eax, eax
        sete r14b
cmm_LBB6_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
full_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r12d, edi
        lea r13, [work_folder]
        mov rdi, r13
        call length
        mov ebx, eax
        mov r15d, eax
        mov rdi, r14
        mov rsi, r13
        mov rdx, r15
        call memcpy
        lea eax, [rbx - 1]
        cmp byte[r14 + rax], 47
        je cmm_LBB7_2
        inc ebx
        mov byte[r14 + r15], 47
        mov r15, rbx
cmm_LBB7_2:
        mov eax, r12d
        lea rcx, [files_mas]
        movzx eax, word[rcx + 2*rax]
        imul r12, rax, 984
        add r12, qword[buf]
        mov rdi, r12
        call length
        mov r13d, eax
        add r14, r15
        lea edx, [r13 + 1]
        mov rdi, r14
        mov rsi, r12
        call memcpy
        add ebx, r13d
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
height:
        push rbp
        mov rbp, rsp
        mov eax, dword[list]
        cmp eax, 22
        push 22
        pop rcx
        cmovb ecx, eax
        imul ecx, ecx, 15
        add ecx, 95
        cmp dword[window_mode], 0
        push 31
        pop rax
        cmove eax, ecx
        pop rbp
        ret
remember_position:
        mov edi, dword[placed_size]
        test edi, edi
        je cmm_LBB9_4
        push rbp
        mov rbp, rsp
        call window_origin
        test rax, rax
        pop rbp
        js cmm_LBB9_4
        mov rcx, rax
        shr rcx, 16
        cmp ecx, 24
        jb cmm_LBB9_4
        movzx eax, ax
        movsxd rdx, dword[window_mode]
        lea rsi, [window_x]
        mov dword[rsi + 4*rdx], eax
        add ecx, -24
        lea rax, [window_y]
        mov dword[rax + 4*rdx], ecx
cmm_LBB9_4:
        ret
bounded:
        push rbp
        mov rbp, rsp
        cmp edi, edx
        mov eax, edx
        cmovl eax, edi
        cmp edx, esi
        cmovl eax, esi
        cmp edi, esi
        cmovl eax, esi
        pop rbp
        ret
place:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movsxd r13, dword[window_mode]
        test r13, r13
        mov eax, 322
        mov r14d, 128
        cmove r14d, eax
        call height
        mov ebx, eax
        lea rax, [window_x]
        mov r15d, dword[rax + 4*r13]
        lea r12, [window_y]
        mov r13d, dword[r12 + 4*r13]
        xor eax, eax
        call work_area
        mov ecx, eax
        shr ecx, 16
        mov esi, 65535
        mov edi, eax
        and edi, esi
        sub edi, r14d
        inc edi
        cmp r15d, edi
        mov edx, edi
        cmovl edx, r15d
        cmp edi, ecx
        cmovl edx, ecx
        cmp r15d, ecx
        cmovl edx, ecx
        mov rdi, rax
        shr rdi, 48
        shr rax, 32
        and eax, esi
        sub eax, ebx
        add eax, -23
        cmp r13d, eax
        mov ecx, eax
        cmovl ecx, r13d
        cmp eax, edi
        cmovl ecx, edi
        cmp r13d, edi
        cmovl ecx, edi
        movsxd rax, dword[window_mode]
        lea rsi, [window_x]
        mov dword[rsi + 4*rax], edx
        mov dword[r12 + 4*rax], ecx
        shl ebx, 16
        or ebx, r14d
        shl ecx, 16
        or ecx, edx
        push 13
        pop rdi
        push 31
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB11_2
        mov dword[placed_size], ebx
cmm_LBB11_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
EventChangeWindowMode:
        push rbp
        mov rbp, rsp
        and dword[dragging], 0
        call remember_position
        xor eax, eax
        cmp dword[window_mode], 0
        sete al
        mov dword[window_mode], eax
        pop rbp
        jmp place
select_row:
        push rbp
        mov rbp, rsp
        cmp dword[list], edi
        jbe cmm_LBB13_5
        mov dword[list+4], edi
        mov eax, dword[list+8]
        cmp eax, edi
        ja cmm_LBB13_4
        add eax, 22
        cmp eax, edi
        ja cmm_LBB13_5
        add edi, -21
cmm_LBB13_4:
        mov dword[list+8], edi
cmm_LBB13_5:
        pop rbp
        ret
launch_tool:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 72
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        push 8
        pop rdi
        lea rdx, [rbp - 96]
        mov rsi, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp rax, -3
        cmovne r14, r15
        push 10
        pop rdi
        push 26
        pop rsi
        mov rdx, r14
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        add rsp, 72
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
EventStopPlaying:
        or dword[queued], -1
        mov rdx, qword[player_run_id]
        test rdx, rdx
        je cmm_LBB15_3
        cmp dword[stop_requested], 0
        jne cmm_LBB15_3
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 2
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[stop_requested], 1
        pop rbp
cmm_LBB15_3:
        ret
EventStartPlaying:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test edi, edi
        js cmm_LBB16_2
        mov ebx, edi
        cmp dword[list], edi
        jle cmm_LBB16_2
        call EventStopPlaying
        mov dword[queued], ebx
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp select_row
cmm_LBB16_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
EventStartPlayingSelectedItem:
        push rbp
        mov rbp, rsp
        mov edi, dword[list+4]
        pop rbp
        jmp EventStartPlaying
EventPlayAndPause:
        push rbp
        mov rbp, rsp
        cmp qword[player_run_id], 0
        je cmm_LBB18_3
        cmp dword[stop_requested], 0
        jne cmm_LBB18_3
        pop rbp
        jmp EventStopPlaying
cmm_LBB18_3:
        pop rbp
        jmp EventStartPlayingSelectedItem
PlaybackIndex:
        push rbp
        mov rbp, rsp
        mov eax, dword[current_playing_file_n]
        test eax, eax
        jns cmm_LBB19_2
        mov eax, dword[list+4]
cmm_LBB19_2:
        pop rbp
        ret
ShuffleIndex:
        push rbp
        mov rbp, rsp
        imul eax, dword[random_state], 1664525
        add eax, 1013904223
        mov dword[random_state], eax
        shr eax, 8
        mov ecx, dword[list]
        dec ecx
        xor edx, edx
        div ecx
        mov ecx, dword[current_playing_file_n]
        test ecx, ecx
        jns cmm_LBB20_2
        mov ecx, dword[list+4]
cmm_LBB20_2:
        xor eax, eax
        cmp edx, ecx
        setge al
        add eax, edx
        pop rbp
        ret
EventPlaybackPrevious:
        cmp dword[shuffle], 0
        je cmm_LBB21_3
        cmp dword[list], 2
        jb cmm_LBB21_3
        push rbp
        mov rbp, rsp
        call ShuffleIndex
        mov edi, eax
        pop rbp
        jmp EventStartPlaying
cmm_LBB21_3:
        mov edi, dword[current_playing_file_n]
        test edi, edi
        jns cmm_LBB21_5
        mov edi, dword[list+4]
cmm_LBB21_5:
        dec edi
        jmp EventStartPlaying
EventPlaybackNext:
        cmp dword[shuffle], 0
        je cmm_LBB22_3
        cmp dword[list], 2
        jb cmm_LBB22_3
        push rbp
        mov rbp, rsp
        call ShuffleIndex
        mov edi, eax
        pop rbp
        jmp EventStartPlaying
cmm_LBB22_3:
        mov edi, dword[current_playing_file_n]
        test edi, edi
        jns cmm_LBB22_5
        mov edi, dword[list+4]
cmm_LBB22_5:
        inc edi
        jmp EventStartPlaying
EventRepeatClick:
        push rbp
        mov rbp, rsp
        xor byte[repeat_track], 1
        pop rbp
        ret
EventShuffleClick:
        push rbp
        mov rbp, rsp
        xor byte[shuffle], 1
        pop rbp
        ret
EventCheckSongFinished:
        push rbp
        mov rbp, rsp
        sub rsp, 4112
        mov rdi, qword[player_run_id]
        test rdi, rdi
        je cmm_LBB25_14
        call child_status
        mov rcx, rax
        xor eax, eax
        cmp rcx, -12
        je cmm_LBB25_20
        and qword[player_run_id], 0
        cmp dword[stop_requested], 0
        jne cmm_LBB25_8
        test rcx, rcx
        je cmm_LBB25_5
        lea rax, [cmm_L_str_3]
        mov qword[status], rax
        jmp cmm_LBB25_8
cmm_LBB25_14:
        mov eax, dword[queued]
        test eax, eax
        jns cmm_LBB25_9
        xor eax, eax
        jmp cmm_LBB25_20
cmm_LBB25_5:
        cmp dword[repeat_track], 0
        je cmm_LBB25_7
        mov edi, dword[current_playing_file_n]
        call EventStartPlaying
        jmp cmm_LBB25_8
cmm_LBB25_7:
        call EventPlaybackNext
cmm_LBB25_8:
        or dword[current_playing_file_n], -1
        and dword[stop_requested], 0
        mov eax, dword[queued]
cmm_LBB25_9:
        test eax, eax
        js cmm_LBB25_19
        cmp eax, dword[list]
        jae cmm_LBB25_19
        lea rsi, [cmm_L_str_4]
        lea rdi, [rbp - 4112]
        push 3
        pop rdx
        call memcpy
        mov edi, dword[queued]
        lea rsi, [rbp - 4109]
        call full_path
        add eax, -4093
        cmp eax, -4096
        jae cmm_LBB25_12
        lea rax, [cmm_L_str_5]
        jmp cmm_LBB25_18
cmm_LBB25_12:
        lea rdi, [cmm_L_str_6]
        lea rsi, [cmm_L_str_7]
        lea rdx, [rbp - 4112]
        call launch_tool
        mov qword[player_run_id], rax
        test rax, rax
        jle cmm_LBB25_16
        mov edi, dword[queued]
        mov dword[current_playing_file_n], edi
        call select_row
        xor eax, eax
        jmp cmm_LBB25_18
cmm_LBB25_16:
        and qword[player_run_id], 0
        lea rax, [cmm_L_str_8]
cmm_LBB25_18:
        mov qword[status], rax
cmm_LBB25_19:
        or dword[queued], -1
        push 1
        pop rax
cmm_LBB25_20:
        add rsp, 4112
        pop rbp
        ret
store_number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r14d, edx
        mov r12, rsi
        mov rbx, rdi
        mov rdi, rsi
        call length
        mov r15d, eax
        mov rdi, rbx
        mov rsi, r12
        mov rdx, r15
        call memcpy
        xor ecx, ecx
        push 10
        pop rsi
cmm_LBB26_1:
        mov eax, r14d
        xor edx, edx
        div esi
        or dl, 48
        mov edi, ecx
        inc ecx
        mov byte[rbp + rdi - 42], dl
        cmp r14d, 9
        mov r14d, eax
        ja cmm_LBB26_1
        mov edx, ecx
        lea rax, [r15 + rbx]
        inc rax
        mov rcx, rdx
cmm_LBB26_3:
        sub rcx, 1
        jb cmm_LBB26_5
        mov dl, byte[rbp + rdx - 43]
        mov byte[rax - 1], dl
        inc rax
        mov rdx, rcx
        jmp cmm_LBB26_3
cmm_LBB26_5:
        mov byte[rax - 1], 10
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
SaveIniConfig:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4248
        lea rdi, [work_folder]
        call length
        mov r14d, eax
        call remember_position
        lea rdi, [app_ini]
        lea rsi, [config]
        mov edx, 65536
        call load_bounded
        cmp eax, -3
        jne cmm_LBB27_1
        lea rsi, [settings_prefix]
        lea rbx, [rbp - 4288]
        push 20
        pop rdx
        mov rdi, rbx
        call memcpy
        lea rdi, [rbp - 4268]
        mov edx, r14d
        lea rsi, [work_folder]
        call memcpy
        lea eax, [r14 + 20]
        add r14d, 21
        mov byte[rbp + rax - 4288], 10
        lea rdi, [r14 + rbp]
        add rdi, -4288
        mov edx, dword[window_mode]
        lea rsi, [cmm_L_str_17]
        call store_number
        mov edx, dword[window_x]
        lea rsi, [cmm_L_str_18]
        mov rdi, rax
        call store_number
        mov edx, dword[window_y]
        lea rsi, [cmm_L_str_19]
        mov rdi, rax
        call store_number
        mov edx, dword[window_x+4]
        lea rsi, [cmm_L_str_20]
        mov rdi, rax
        call store_number
        mov edx, dword[window_y+4]
        lea rsi, [cmm_L_str_21]
        mov rdi, rax
        call store_number
        sub rax, rbx
        lea rdx, [settings]
        push 11
        pop rdi
        xor esi, esi
        mov rcx, rbx
        mov r8, rax
        jmp cmm_LBB27_8
cmm_LBB27_1:
        test eax, eax
        js cmm_LBB27_9
        lea rdi, [config]
        lea rsi, [cmm_L_str_9]
        lea rdx, [cmm_L_str_10]
        lea r8, [work_folder]
        mov ecx, eax
        mov r9d, 65536
        call ini_store
        mov r15d, eax
        mov eax, dword[window_mode]
        mov dword[rbp - 4288], eax
        mov eax, dword[window_x]
        mov dword[rbp - 4284], eax
        mov eax, dword[window_y]
        mov dword[rbp - 4280], eax
        mov eax, dword[window_x+4]
        mov dword[rbp - 4276], eax
        mov eax, dword[window_y+4]
        mov dword[rbp - 4272], eax
        lea rbx, [cmm_Lreltable_SaveIniConfig]
        xor r14d, r14d
        lea r13, [rbp - 52]
        mov r12, rbx
cmm_LBB27_3:
        cmp r14, 4
        ja cmm_LBB27_5
        test r15d, r15d
        js cmm_LBB27_5
        mov edx, dword[rbp + 4*r14 - 4288]
        mov rdi, r13
        lea rsi, [cmm_L_str_16]
        call store_number
        mov byte[rax - 1], 0
        movsxd rdx, dword[rbx]
        add rdx, r12
        lea rdi, [config]
        lea rsi, [cmm_L_str_9]
        mov ecx, r15d
        mov r8, r13
        mov r9d, 65536
        call ini_store
        mov r15d, eax
        inc r14
        add rbx, 4
        jmp cmm_LBB27_3
cmm_LBB27_5:
        test r15d, r15d
        jle cmm_LBB27_9
        mov r8d, r15d
        lea rdx, [app_ini]
        lea rcx, [config]
        push 11
        pop rdi
        xor esi, esi
cmm_LBB27_8:
        call cmm_call
cmm_LBB27_9:
        add rsp, 4248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
load_number:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, ecx
        lea rcx, [rbp - 14]
        push 6
        pop r8
        call pixie_setting
        test eax, eax
        jle cmm_LBB28_4
        mov eax, eax
        xor ecx, ecx
        xor edx, edx
cmm_LBB28_2:
        cmp rax, rcx
        je cmm_LBB28_3
        movsx esi, byte[rbp + rcx - 14]
        add esi, -48
        cmp esi, 9
        ja cmm_LBB28_4
        imul edx, edx, 10
        add esi, edx
        inc rcx
        mov edx, esi
        jmp cmm_LBB28_2
cmm_LBB28_3:
        mov ebx, edx
cmm_LBB28_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
LoadIniConfig:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, rdi
        mov rax, 281470681743460
        mov qword[window_x], rax
        mov rax, 281470681743450
        mov qword[window_y], rax
        lea rdi, [app_ini]
        lea rsi, [config]
        mov edx, 65536
        call load_bounded
        mov r12, rax
        mov ebx, r12d
        cmp r12d, -3
        jne cmm_LBB29_2
        lea rdi, [settings]
        lea rsi, [config]
        mov edx, 65536
        call load_bounded
        mov rbx, rax
cmm_LBB29_2:
        test ebx, ebx
        jle cmm_LBB29_4
        lea r14, [config]
        lea rdx, [cmm_L_str_10]
        mov rdi, r14
        mov esi, ebx
        mov rcx, r15
        mov r8d, 4096
        call pixie_setting
        cmp r12d, -3
        lea rax, [cmm_L_str_22]
        lea rdx, [cmm_L_str_11]
        cmove rdx, rax
        mov rdi, r14
        mov esi, ebx
        xor ecx, ecx
        call load_number
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[window_mode], ecx
        mov ecx, dword[window_x]
        lea rdx, [cmm_L_str_12]
        mov rdi, r14
        mov esi, ebx
        call load_number
        mov dword[window_x], eax
        mov ecx, dword[window_y]
        lea rdx, [cmm_L_str_13]
        mov rdi, r14
        mov esi, ebx
        call load_number
        mov dword[window_y], eax
        mov ecx, dword[window_x+4]
        lea rdx, [cmm_L_str_14]
        mov rdi, r14
        mov esi, ebx
        call load_number
        mov dword[window_x+4], eax
        mov ecx, dword[window_y+4]
        lea rdx, [cmm_L_str_15]
        mov rdi, r14
        mov esi, ebx
        call load_number
        mov dword[window_y+4], eax
cmm_LBB29_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
AddEntry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor r15d, r15d
        cmp esi, 983
        ja cmm_LBB30_6
        mov ebx, esi
        mov r14, rdi
        mov ecx, dword[list]
        cmp ecx, dword[AddEntry.slots]
        jne cmm_LBB30_2
        lea eax, [rcx + rcx]
        mov edx, 2000
        cmp eax, edx
        cmovb edx, eax
        test ecx, ecx
        push 32
        pop r12
        cmovne r12d, edx
        imul edx, r12d, 984
        xor r15d, r15d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB30_6
        mov qword[buf], rax
        mov dword[AddEntry.slots], r12d
        mov ecx, dword[list]
        jmp cmm_LBB30_5
cmm_LBB30_2:
        mov rax, qword[buf]
cmm_LBB30_5:
        mov edx, ecx
        lea rsi, [files_mas]
        mov word[rsi + 2*rdx], cx
        movzx ecx, cx
        imul edi, ecx, 984
        add rdi, rax
        inc ebx
        mov rsi, r14
        mov rdx, rbx
        call memcpy
        inc dword[list]
        push 1
        pop r15
cmm_LBB30_6:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
SortByName:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15d, esi
        mov r14d, edi
cmm_LBB31_1:
        movsxd rcx, r15d
        mov rax, rcx
        mov qword[rbp - 48], rcx
        mov eax, ecx
        mov qword[rbp - 56], rax
        mov qword[rbp - 64], r15
cmm_LBB31_2:
        cmp r14d, r15d
        jge cmm_LBB31_14
        lea eax, [r14 + r15]
        cdq
        push 2
        pop rcx
        idiv ecx
        cdqe
        lea rsi, [files_mas]
        movzx ecx, word[rsi + 2*rax]
        mov rdi, qword[rbp - 48]
        movzx edx, word[rsi + 2*rdi]
        mov word[rsi + 2*rax], dx
        mov word[rsi + 2*rdi], cx
        mov rbx, r14
        mov r14, qword[buf]
        movsxd r15, ebx
        lea r12, [rsi + 2*r15]
        mov qword[rbp - 72], rbx
cmm_LBB31_4:
        movsxd r13, ebx
        cmp r15, qword[rbp - 48]
        jge cmm_LBB31_5
        mov eax, r15d
        lea rcx, [files_mas]
        movzx eax, word[rcx + 2*rax]
        imul rdi, rax, 984
        add rdi, r14
        mov rax, qword[rbp - 56]
        movzx eax, word[rcx + 2*rax]
        imul rsi, rax, 984
        add rsi, r14
        call compare
        test eax, eax
        js cmm_LBB31_8
        jne cmm_LBB31_12
        movzx eax, word[r12]
        lea rcx, [files_mas]
        mov rdx, qword[rbp - 48]
        cmp ax, word[rcx + 2*rdx]
        jb cmm_LBB31_11
        jmp cmm_LBB31_12
cmm_LBB31_8:
        movzx eax, word[r12]
cmm_LBB31_11:
        lea rdx, [files_mas]
        movzx ecx, word[rdx + 2*r13]
        mov word[rdx + 2*r13], ax
        mov word[r12], cx
        inc ebx
cmm_LBB31_12:
        inc r15
        add r12, 2
        jmp cmm_LBB31_4
cmm_LBB31_5:
        lea rdx, [files_mas]
        movzx eax, word[rdx + 2*r13]
        mov rsi, qword[rbp - 48]
        movzx ecx, word[rdx + 2*rsi]
        mov word[rdx + 2*r13], cx
        mov word[rdx + 2*rsi], ax
        mov r15, qword[rbp - 64]
        mov eax, r15d
        sub eax, r13d
        mov r14, qword[rbp - 72]
        sub r13d, r14d
        cmp r13d, eax
        jge cmm_LBB31_13
        lea esi, [rbx - 1]
        mov edi, r14d
        call SortByName
        inc ebx
        mov r14d, ebx
        jmp cmm_LBB31_2
cmm_LBB31_13:
        lea edi, [rbx + 1]
        mov rsi, qword[rbp - 56]
        call SortByName
        dec ebx
        mov r15d, ebx
        jmp cmm_LBB31_1
cmm_LBB31_14:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SetOpenedFileFirst:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], rdi
        mov r15d, dword[list]
        mov r12, qword[buf]
        xor r14d, r14d
        test r15d, r15d
        cmovle r15d, r14d
        lea r13, [files_mas]
cmm_LBB32_1:
        cmp r15, r14
        je cmm_LBB32_7
        movzx ebx, word[r13]
        imul rsi, rbx, 984
        add rsi, r12
        mov rdi, qword[rbp - 48]
        call compare
        test eax, eax
        je cmm_LBB32_3
        inc r14
        add r13, 2
        jmp cmm_LBB32_1
cmm_LBB32_3:
        lea rax, [files_mas]
cmm_LBB32_4:
        test r14, r14
        jle cmm_LBB32_7
        movzx ecx, word[rax + 2*r14 - 2]
        mov word[rax + 2*r14 - 2], bx
        mov word[rax + 2*r14], cx
        dec r14
        jmp cmm_LBB32_4
cmm_LBB32_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
EntryName:
        push rbp
        mov rbp, rsp
        lea rax, [entry_name]
        cmp byte[rax], 0
        jne cmm_LBB33_12
        xor esi, esi
        push 8
        pop rcx
        lea rdx, [folder_entry]
cmm_LBB33_2:
        cmp rsi, 8
        je cmm_LBB33_5
        mov dil, byte[rdx + rsi + 16]
        cmp dil, 32
        je cmm_LBB33_4
        mov byte[rax + rsi], dil
        inc rsi
        jmp cmm_LBB33_2
cmm_LBB33_4:
        mov ecx, esi
cmm_LBB33_5:
        cmp byte[rdx + 24], 32
        je cmm_LBB33_11
        mov esi, ecx
        mov byte[rax + rsi], 46
        add ecx, 4
        add rdx, 24
        inc rsi
        push 3
        pop rdi
cmm_LBB33_7:
        sub rdi, 1
        jb cmm_LBB33_11
        mov r8b, byte[rdx]
        cmp r8b, 32
        je cmm_LBB33_10
        mov byte[rax + rsi], r8b
        inc rdx
        inc rsi
        jmp cmm_LBB33_7
cmm_LBB33_10:
        mov ecx, esi
cmm_LBB33_11:
        mov ecx, ecx
        mov byte[rax + rcx], 0
cmm_LBB33_12:
        lea rax, [entry_name]
        pop rbp
        ret
OpenDirectory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 48], rdx
        mov r14, rsi
        mov r15, rdi
        and dword[list], 0
        test rsi, rsi
        je cmm_LBB34_2
        mov rdi, r14
        call length
        mov rdi, r14
        mov esi, eax
        call AddEntry
        test eax, eax
        je cmm_LBB34_18
cmm_LBB34_2:
        mov rax, qword[rbp - 48]
        dec eax
        mov qword[rbp - 56], rax
        lea rbx, [folder_entry]
        lea r12, [entry_name]
cmm_LBB34_3:
        mov esi, dword[list]
        cmp esi, 1999
        ja cmm_LBB34_17
        mov rdi, r15
        call ReadFolderEntry
        test rax, rax
        jle cmm_LBB34_15
        test byte[rbx], 16
        jne cmm_LBB34_3
        call EntryName
        mov rdi, r12
        call length
        mov r13d, eax
        mov rdi, r12
        call supported
        test eax, eax
        je cmm_LBB34_3
        xor eax, eax
        mov rcx, qword[rbp - 56]
        lea rdx, [work_folder]
        cmp byte[rcx + rdx], 47
        mov rcx, qword[rbp - 48]
        lea ecx, [r13 + rcx]
        setne al
        add eax, ecx
        cmp eax, 4095
        ja cmm_LBB34_3
        test r14, r14
        je cmm_LBB34_11
        mov rdi, r14
        mov rsi, r12
        call compare
        test eax, eax
        je cmm_LBB34_10
cmm_LBB34_11:
        mov rdi, r12
        mov esi, r13d
        call AddEntry
        test eax, eax
        jne cmm_LBB34_3
        jmp cmm_LBB34_12
cmm_LBB34_10:
        mov rdi, qword[buf]
        inc r13d
        mov rsi, r12
        mov rdx, r13
        call memcpy
        jmp cmm_LBB34_3
cmm_LBB34_15:
        js cmm_LBB34_16
cmm_LBB34_13:
        mov esi, dword[list]
        test esi, esi
        jne cmm_LBB34_17
        lea rax, [cmm_L_str_25]
        mov qword[status], rax
        xor esi, esi
        jmp cmm_LBB34_17
cmm_LBB34_18:
        lea rax, [cmm_L_str_23]
        mov qword[status], rax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB34_16:
        lea rax, [cmm_L_str_24]
        mov qword[status], rax
        mov esi, dword[list]
cmm_LBB34_17:
        dec esi
        xor edi, edi
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp SortByName
cmm_LBB34_12:
        lea rax, [cmm_L_str_23]
        mov qword[status], rax
        jmp cmm_LBB34_13
EventOpenFolder:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4168
        mov r15, rdi
        call length
        mov r14d, eax
        mov eax, -4096
        lea ecx, [r14 + rax]
        cmp ecx, eax
        ja cmm_LBB35_2
        lea rax, [cmm_L_str_26]
        jmp cmm_LBB35_4
cmm_LBB35_2:
        push 8
        pop rdi
        lea rdx, [rbp - 112]
        mov rsi, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB35_6
        lea rax, [cmm_L_str_27]
cmm_LBB35_4:
        mov qword[status], rax
cmm_LBB35_5:
        add rsp, 4168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB35_6:
        test byte[rbp - 104], 16
        jne cmm_LBB35_11
        mov rdi, r15
        call basename
        test rax, rax
        je cmm_LBB35_11
        mov rbx, rax
        mov rdi, rax
        call supported
        test eax, eax
        je cmm_LBB35_20
        mov rdi, rbx
        call length
        cmp eax, 984
        jb cmm_LBB35_21
        lea rax, [cmm_L_str_29]
        jmp cmm_LBB35_4
cmm_LBB35_11:
        xor r13d, r13d
        xor ebx, ebx
cmm_LBB35_12:
        mov edx, r14d
        lea rdi, [rbp - 4208]
        mov rsi, r15
        call memcpy
        cmp r14d, 1
        jne cmm_LBB35_14
        push 1
        pop r14
        jmp cmm_LBB35_16
cmm_LBB35_14:
        lea eax, [r14 - 1]
        cmp byte[rbp + rax - 4208], 47
        jne cmm_LBB35_16
        lea ecx, [r14 - 2]
        cmp byte[rbp + rcx - 4208], 58
        cmove eax, r14d
        mov r14d, eax
cmm_LBB35_16:
        mov eax, r14d
        mov byte[rbp + rax - 4208], 0
        xor eax, eax
        call media_generation
        mov r12, rax
        push 4
        pop rdi
        lea rsi, [rbp - 4208]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB35_19
        mov r15, rax
        call remember_position
        call EventStopPlaying
        or dword[current_playing_file_n], -1
        and qword[list+4], 0
        mov qword[folder_generation], r12
        and qword[status], 0
        lea edx, [r14 + 1]
        lea rdi, [work_folder]
        lea rsi, [rbp - 4208]
        call memcpy
        mov rdi, r15
        mov rsi, rbx
        mov edx, r14d
        call OpenDirectory
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call place
        cmp dword[list], 0
        setne al
        and r13b, al
        cmp r13b, 1
        jne cmm_LBB35_5
        mov rdi, rbx
        call SetOpenedFileFirst
        call EventStartPlayingSelectedItem
        jmp cmm_LBB35_5
cmm_LBB35_19:
        lea rax, [cmm_L_str_31]
        jmp cmm_LBB35_4
cmm_LBB35_20:
        lea rax, [cmm_L_str_28]
        jmp cmm_LBB35_4
cmm_LBB35_21:
        mov r14d, ebx
        sub r14d, r15d
        je cmm_LBB35_23
        mov r13b, 1
        jmp cmm_LBB35_12
cmm_LBB35_23:
        lea rax, [cmm_L_str_30]
        jmp cmm_LBB35_4
basename:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [rdi + 1]
cmm_LBB36_1:
        movzx edx, byte[rcx - 1]
        cmp edx, 47
        je cmm_LBB36_4
        test edx, edx
        jne cmm_LBB36_5
        jmp cmm_LBB36_3
cmm_LBB36_4:
        mov rax, rcx
cmm_LBB36_5:
        inc rcx
        jmp cmm_LBB36_1
cmm_LBB36_3:
        pop rbp
        ret
EventRemoveItemFromList:
        cmp dword[list], 0
        je cmm_LBB37_21
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, dword[current_playing_file_n]
        mov eax, dword[list+4]
        cmp ecx, eax
        jne cmm_LBB37_3
        call EventStopPlaying
        or dword[current_playing_file_n], -1
        mov eax, dword[list+4]
        jmp cmm_LBB37_5
cmm_LBB37_21:
        ret
cmm_LBB37_3:
        jle cmm_LBB37_5
        dec ecx
        mov dword[current_playing_file_n], ecx
cmm_LBB37_5:
        mov ecx, dword[queued]
        cmp ecx, eax
        jne cmm_LBB37_7
        push -1
        pop rcx
        jmp cmm_LBB37_9
cmm_LBB37_7:
        jle cmm_LBB37_10
        dec ecx
cmm_LBB37_9:
        mov dword[queued], ecx
cmm_LBB37_10:
        call remember_position
        mov edx, dword[list+4]
        lea rbx, [files_mas]
        movzx r14d, word[rbx + 2*rdx]
        movzx ecx, r14w
        mov eax, dword[list]
        dec eax
        mov dword[list], eax
cmm_LBB37_11:
        cmp rdx, rax
        jae cmm_LBB37_12
        movzx esi, word[rbx + 2*rdx + 2]
        mov word[rbx + 2*rdx], si
        inc rdx
        jmp cmm_LBB37_11
cmm_LBB37_12:
        cmp eax, ecx
        jbe cmm_LBB37_17
        mov rdx, qword[buf]
        imul rdi, rcx, 984
        add rdi, rdx
        imul esi, eax, 984
        add rsi, rdx
        mov edx, 984
        call memcpy
        mov eax, dword[list]
        xor ecx, ecx
cmm_LBB37_14:
        cmp rax, rcx
        je cmm_LBB37_17
        movzx edx, word[rbx + 2*rcx]
        inc rcx
        cmp eax, edx
        jne cmm_LBB37_14
        mov word[rbx + 2*rcx - 2], r14w
cmm_LBB37_17:
        cmp dword[list+4], eax
        pop rbx
        pop r14
        pop rbp
        jb cmm_LBB37_19
        xor ecx, ecx
        mov edx, eax
        sub edx, 1
        cmovb edx, ecx
        mov dword[list+4], edx
cmm_LBB37_19:
        xor ecx, ecx
        sub eax, 22
        cmovb eax, ecx
        cmp dword[list+8], eax
        jbe place
        mov dword[list+8], eax
        jmp place
EventPermanentlyDeleteFile:
        cmp dword[list], 0
        je cmm_LBB38_6
        push rbp
        mov rbp, rsp
        cmp qword[player_run_id], 0
        je cmm_LBB38_4
        mov eax, dword[current_playing_file_n]
        cmp eax, dword[list+4]
        jne cmm_LBB38_4
        call EventStopPlaying
        mov rdx, qword[player_run_id]
        push 10
        pop rdi
        push 11
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        and qword[player_run_id], 0
        or dword[current_playing_file_n], -1
        and dword[stop_requested], 0
cmm_LBB38_4:
        mov rsi, qword[folder_generation]
        lea rdi, [remove_path]
        call delete_file
        test rax, rax
        pop rbp
        je EventRemoveItemFromList
        lea rax, [cmm_L_str_32]
        mov qword[status], rax
cmm_LBB38_6:
        ret
EventShowTagInfo:
        cmp dword[list], 0
        je cmm_LBB39_12
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 4192
        mov edi, dword[list+4]
        lea rax, [files_mas]
        movzx eax, word[rax + 2*rdi]
        imul rbx, rax, 984
        add rbx, qword[buf]
        lea rsi, [rbp - 4208]
        call full_path
        mov rdi, rbx
        call length
        cmp eax, 4
        jb cmm_LBB39_4
        mov eax, eax
        lea rdi, [rbx + rax]
        add rdi, -4
        lea rsi, [cmm_L_str]
        call compare
        test eax, eax
        je cmm_LBB39_3
cmm_LBB39_4:
        xor ebx, ebx
        push 8
        pop rdi
        lea rsi, [rbp - 4208]
        lea rdx, [rbp - 112]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB39_6
        lea rax, [cmm_L_str_35]
        mov qword[status], rax
        jmp cmm_LBB39_11
cmm_LBB39_6:
        mov rcx, qword[rbp - 112]
        push 10
        pop rsi
cmm_LBB39_7:
        mov rax, rcx
        xor edx, edx
        div rsi
        or dl, 48
        mov edi, ebx
        inc ebx
        mov byte[rbp + rdi - 48], dl
        cmp rcx, 9
        mov rcx, rax
        ja cmm_LBB39_7
        mov edi, ebx
        dec ebx
        xor eax, eax
        lea r14, [detail]
cmm_LBB39_9:
        cmp rdi, rax
        je cmm_LBB39_10
        mov ecx, ebx
        mov cl, byte[rbp + rcx - 48]
        mov byte[rax + r14], cl
        inc rax
        dec ebx
        jmp cmm_LBB39_9
cmm_LBB39_10:
        add rdi, r14
        lea rsi, [cmm_L_str_36]
        push 7
        pop rdx
        call memcpy
        mov qword[status], r14
        jmp cmm_LBB39_11
cmm_LBB39_3:
        lea rdi, [cmm_L_str_33]
        lea rsi, [cmm_L_str_34]
        lea rdx, [rbp - 4208]
        call launch_tool
        test rax, rax
        jle cmm_LBB39_4
cmm_LBB39_11:
        add rsp, 4192
        pop rbx
        pop r14
        pop rbp
cmm_LBB39_12:
        ret
box:
        push rbp
        mov rbp, rsp
        push rbx
        add ecx, esi
        add edx, edi
        cmp dword[window_mode], 0
        mov r9d, 322
        mov eax, 128
        cmove eax, r9d
        mov edi, edi
        mov r9d, eax
        imul r9d, esi
        lea r10, [frame]
cmm_LBB40_1:
        mov r11, rdi
        cmp esi, ecx
        jb cmm_LBB40_2
        jmp cmm_LBB40_5
cmm_LBB40_4:
        lea ebx, [r9 + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB40_2:
        cmp r11, rdx
        jb cmm_LBB40_4
        inc esi
        add r9, rax
        jmp cmm_LBB40_1
cmm_LBB40_5:
        pop rbx
        pop rbp
        ret
skin_piece:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp dword[window_mode], 0
        mov r10d, 322
        mov eax, 128
        cmove eax, r10d
        mov edx, edx
        imul esi, eax
        add esi, edi
        imul edi, r9d, 447
        add edi, r8d
        add edi, 1024
        xor r8d, r8d
        lea r9, [pixie_skin]
        lea r10, [frame]
cmm_LBB41_1:
        mov r11d, edi
        mov ebx, esi
        mov r14, rdx
        cmp r8d, ecx
        je cmm_LBB41_5
cmm_LBB41_2:
        sub r14, 1
        jb cmm_LBB41_3
        mov r15d, r11d
        movzx r15d, byte[r9 + r15]
        mov r15d, dword[r9 + 4*r15]
        mov r12d, ebx
        mov dword[r10 + 4*r12], r15d
        inc ebx
        inc r11d
        jmp cmm_LBB41_2
cmm_LBB41_3:
        inc r8d
        add esi, eax
        add edi, 447
        jmp cmm_LBB41_1
cmm_LBB41_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
draw_label:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov ebx, r9d
        mov r12d, r8d
        mov r13, rcx
        mov dword[rbp - 44], edx
        mov r15d, esi
        mov r14d, edi
        mov rdi, rcx
        call length
        mov ecx, eax
        lea rax, [rcx + r13]
        test ebx, ebx
        je cmm_LBB42_1
        mov edx, dword[rbp - 44]
        mov esi, r15d
        mov edi, r14d
cmm_LBB42_3:
        test rcx, rcx
        je cmm_LBB42_6
        lea r8, [rcx - 1]
        cmp byte[r13 + rcx - 1], 46
        mov rcx, r8
        jne cmm_LBB42_3
        add r8, r13
        mov rax, r8
        jmp cmm_LBB42_6
cmm_LBB42_1:
        mov edx, dword[rbp - 44]
        mov esi, r15d
        mov edi, r14d
cmm_LBB42_6:
        xor ecx, ecx
cmm_LBB42_7:
        add r12d, -1
        setb r8b
        cmp r13, rax
        jae cmm_LBB42_15
        test r8b, r8b
        je cmm_LBB42_15
        lea r8d, [rcx + 4]
        cmp r8d, 192
        ja cmm_LBB42_15
        mov r10b, byte[r13]
        inc r13
        mov r11, r13
cmm_LBB42_11:
        mov r9d, ecx
        mov r13, r11
        mov ecx, ecx
        mov byte[rbp + rcx - 240], r10b
        cmp r11, rax
        jae cmm_LBB42_14
        mov r10b, byte[r13]
        mov ecx, r10d
        and cl, -64
        cmp cl, -128
        jne cmm_LBB42_14
        lea r8d, [r9 + 2]
        lea ecx, [r9 + 1]
        lea r11, [r13 + 1]
        cmp r8d, 193
        jb cmm_LBB42_11
cmm_LBB42_14:
        inc r9d
        mov ecx, r9d
        jmp cmm_LBB42_7
cmm_LBB42_15:
        mov eax, ecx
        mov byte[rbp + rax - 240], 0
        lea rcx, [rbp - 240]
        call draw_text
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
thumb_size:
        push rbp
        mov rbp, rsp
        mov eax, 7172
        xor edx, edx
        div dword[list]
        cmp eax, 13
        push 12
        pop rcx
        cmovb eax, ecx
        pop rbp
        ret
thumb_top:
        push rbp
        mov rbp, rsp
        mov ecx, dword[list]
        mov eax, 7172
        xor edx, edx
        div ecx
        cmp eax, 13
        push 12
        pop rdx
        cmovae edx, eax
        mov eax, 326
        sub eax, edx
        imul eax, dword[list+8]
        add ecx, -22
        xor edx, edx
        div ecx
        add eax, 77
        pop rbp
        ret
scroll_to:
        push rbp
        mov rbp, rsp
        mov r8d, dword[list]
        xor ecx, ecx
        mov eax, 7172
        xor edx, edx
        div r8d
        cmp eax, 13
        push 12
        pop rdx
        cmovae edx, eax
        mov esi, 326
        sub esi, edx
        sub edi, dword[grab_y]
        lea r9d, [rdi - 77]
        cmp r9d, esi
        cmovge r9d, esi
        cmp edi, 77
        cmovl r9d, ecx
        sub r8d, 22
        cmovb r9d, ecx
        imul r9d, r8d
        mov di, 2
        mov eax, esi
        cwd
        idiv di
        cwde
        add eax, r9d
        xor edx, edx
        div esi
        cmp dword[list+8], eax
        je cmm_LBB45_2
        mov dword[list+8], eax
        push 1
        pop rcx
cmm_LBB45_2:
        mov eax, ecx
        pop rbp
        ret
EventDragWindow:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor eax, eax
        call drag_pointer
        bt rax, 32
        jb cmm_LBB46_2
cmm_LBB46_1:
        and dword[dragging], 0
cmm_LBB46_6:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB46_2:
        movzx ebx, ax
        cmp dword[dragging], 1
        jne cmm_LBB46_7
        shr eax, 16
        sub eax, dword[grab_x]
        sub ebx, dword[grab_y]
        add ebx, -24
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        test ebx, ebx
        cmovle ebx, ecx
        cmp eax, dword[window_x+4]
        jne cmm_LBB46_5
        cmp ebx, dword[window_y+4]
        je cmm_LBB46_6
cmm_LBB46_5:
        mov dword[window_x+4], eax
        mov dword[window_y+4], ebx
        call place
        jmp cmm_LBB46_6
cmm_LBB46_7:
        mov edi, dword[placed_size]
        call window_origin
        test rax, rax
        js cmm_LBB46_1
        cmp dword[list], 22
        jbe cmm_LBB46_1
        shr rax, 16
        sub ebx, eax
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp scroll_to
DrawScroller:
        cmp dword[list], 23
        jae cmm_LBB47_2
        ret
cmm_LBB47_2:
        push rbp
        mov rbp, rsp
        push 75
        pop rsi
        push 9
        pop rdx
        mov edi, 313
        mov ecx, 330
        mov r8d, 1184274
        call box
        call thumb_top
        mov esi, eax
        mov eax, 7172
        xor edx, edx
        div dword[list]
        cmp eax, 13
        push 12
        pop rcx
        cmovae ecx, eax
        push 5
        pop rdx
        mov edi, 315
        mov r8d, 12303291
        pop rbp
        jmp box
DrawPlayList:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor eax, eax
        cmp dword[list], 23
        setb al
        lea r15d, [rax + 8*rax]
        add r15d, 313
        call height
        lea ecx, [rax - 95]
        xor ebx, ebx
        push 75
        pop r14
        xor edi, edi
        mov esi, r14d
        mov dword[rbp - 44], r15d
        mov edx, r15d
        mov r8d, 3223601
        call box
        push 20
        pop r15
        push 36
        pop r12
        push 1
        pop r13
cmm_LBB48_1:
        cmp ebx, 22
        je cmm_LBB48_8
        mov eax, dword[list+8]
        add eax, ebx
        cmp eax, dword[list]
        jae cmm_LBB48_8
        cmp eax, dword[list+4]
        jne cmm_LBB48_5
        xor edi, edi
        mov esi, r14d
        mov edx, dword[rbp - 44]
        push 15
        pop rcx
        mov r8d, 4408131
        call box
        mov eax, dword[list+8]
        add eax, ebx
cmm_LBB48_5:
        mov edx, 11382445
        cmp eax, dword[current_playing_file_n]
        jne cmm_LBB48_7
        push 6
        pop rdi
        mov esi, r14d
        mov edx, 15658734
        lea rcx, [cmm_L_str_37]
        call draw_text
        mov eax, dword[list+8]
        add eax, ebx
        mov edx, 1549004
cmm_LBB48_7:
        mov eax, eax
        lea rcx, [files_mas]
        movzx eax, word[rcx + 2*rax]
        imul rcx, rax, 984
        add rcx, qword[buf]
        mov edi, r15d
        mov esi, r14d
        mov r8d, r12d
        mov r9d, r13d
        call draw_label
        inc ebx
        add r14d, 15
        jmp cmm_LBB48_1
cmm_LBB48_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawScroller
DrawPixieTitle:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        push 8
        pop rdi
        push 4
        pop rsi
        push 28
        pop r8
        mov edx, 15658734
        xor r9d, r9d
        pop rbp
        jmp draw_label
DrawTopPanel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp qword[player_run_id], 0
        setne al
        cmp dword[stop_requested], 0
        sete r15b
        and r15b, al
        cmp dword[window_mode], 1
        jne cmm_LBB50_3
        push 126
        pop rbx
        push 2
        pop rdx
        push 31
        pop r14
        mov edi, ebx
        xor esi, esi
        mov ecx, r14d
        mov r8d, 1184274
        call box
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 321
        xor r9d, r9d
        call skin_piece
        test r15b, r15b
        je cmm_LBB50_15
        push 46
        pop rdi
        push 6
        pop rsi
        push 27
        pop rdx
        push 19
        pop rcx
        push 32
        pop r9
        mov r8d, 405
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp skin_piece
cmm_LBB50_3:
        push 75
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 322
        xor r8d, r8d
        xor r9d, r9d
        call skin_piece
        test r15b, r15b
        je cmm_LBB50_5
        push 47
        pop rdi
        push 46
        pop rsi
        push 41
        pop rdx
        push 21
        pop rcx
        push 32
        pop r9
        mov r8d, 323
        call skin_piece
cmm_LBB50_5:
        cmp dword[repeat_track], 0
        je cmm_LBB50_7
        push 51
        pop rsi
        push 14
        pop rcx
        push 34
        pop r9
        mov edi, 189
        mov edx, ecx
        mov r8d, 366
        call skin_piece
cmm_LBB50_7:
        cmp dword[shuffle], 0
        je cmm_LBB50_9
        push 51
        pop rsi
        push 14
        pop rcx
        push 34
        pop r9
        mov edi, 212
        mov edx, ecx
        mov r8d, 381
        call skin_piece
cmm_LBB50_9:
        lea rbx, [work_folder]
        mov rdi, rbx
        call basename
        cmp byte[work_folder], 0
        lea rdi, [cmm_L_str_9]
        cmovne rdi, rbx
        cmp byte[rax], 0
        cmovne rdi, rax
        call DrawPixieTitle
        mov rcx, qword[status]
        test rcx, rcx
        je cmm_LBB50_12
        push 8
        pop rdi
        push 23
        pop rsi
        push 38
        pop r8
        mov edx, 11382445
        xor r9d, r9d
        jmp cmm_LBB50_11
cmm_LBB50_12:
        mov eax, dword[current_playing_file_n]
        test eax, eax
        js cmm_LBB50_14
        lea rcx, [files_mas]
        movzx eax, word[rcx + 2*rax]
        imul rcx, rax, 984
        add rcx, qword[buf]
        push 8
        pop rdi
        push 23
        pop rsi
        push 38
        pop r8
        push 1
        pop r9
        mov edx, 1549004
cmm_LBB50_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_label
cmm_LBB50_14:
        cmp dword[list], 0
        je cmm_LBB50_16
cmm_LBB50_15:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB50_16:
        lea rcx, [cmm_L_str_28]
        push 8
        pop rdi
        push 23
        pop rsi
        mov edx, 11382445
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
draw_window:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        call DrawTopPanel
        cmp dword[window_mode], 1
        jne cmm_LBB51_1
        push 31
        pop rsi
        mov edi, 128
        add rsp, 24
        pop rbx
        pop rbp
        jmp present
cmm_LBB51_1:
        call DrawPlayList
        call height
        mov ebx, eax
        lea esi, [rbx - 20]
        push 20
        pop rcx
        xor edi, edi
        mov edx, 322
        mov r8d, 1184274
        call box
        push 13
        pop rdi
        push 80
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rcx, rax
        mov rax, 13564877623795813
        mov qword[rbp - 19], rax
        mov rax, 3467883233871163222
        mov qword[rbp - 24], rax
        test rcx, rcx
        js cmm_LBB51_3
        push 10
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        add al, 48
        mov byte[rbp - 17], al
        add dl, 48
        mov byte[rbp - 16], dl
cmm_LBB51_3:
        mov eax, 4294967295
        cmp rcx, rax
        lea rax, [cmm_L_str_39]
        lea rdx, [rbp - 24]
        cmovg rdx, rax
        cmp dword[deleting], 0
        lea rcx, [cmm_L_str_38]
        cmove rcx, rdx
        mov esi, ebx
        add esi, -18
        push 8
        pop rdi
        mov edx, 11382445
        call draw_text
        mov edi, 322
        mov esi, ebx
        call present
        add rsp, 24
        pop rbx
        pop rbp
        ret
EventFileDialogOpen:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        jmp open_file_dialog
EventShowAbout:
        push rbp
        mov rbp, rsp
        mov rdi, qword[about_pid]
        test rdi, rdi
        jle cmm_LBB53_2
        call child_status
        cmp rax, -12
        je cmm_LBB53_4
cmm_LBB53_2:
        lea rdi, [cmm_L_str_40]
        lea rsi, [cmm_L_str_41]
        lea rdx, [cmm_L_str_42]
        call launch_tool
        mov qword[about_pid], rax
        test rax, rax
        jns cmm_LBB53_4
        and qword[about_pid], 0
        lea rax, [cmm_L_str_43]
        mov qword[status], rax
cmm_LBB53_4:
        pop rbp
        ret
DrawAboutWindow:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r15d, r15d
        push 13
        pop rbx
        push 31
        pop rsi
        mov edx, 26870082
        mov ecx, 13107350
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        lea rdx, [cmm_L_str_60]
        push 35
        pop rsi
        push 11
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, 322
        mov ecx, 410
        mov r8d, 1184274
        call box
        push 1
        pop rdi
        mov esi, edi
        mov edx, 320
        mov ecx, 408
        mov r8d, 2368548
        call box
        lea rcx, [cmm_L_str_61]
        push 65
        pop rdi
        push 14
        pop rsi
        mov edx, 16117683
        call draw_text
        push 40
        pop rbx
        lea r12, [reltable.DrawAboutWindow]
        push 12
        pop r14
cmm_LBB54_1:
        cmp r15, 72
        je cmm_LBB54_2
        movsxd rcx, dword[r15 + r12]
        add rcx, r12
        mov edi, r14d
        mov esi, ebx
        mov edx, 11382445
        call draw_text
        add r15, 4
        add ebx, 18
        jmp cmm_LBB54_1
cmm_LBB54_2:
        push 80
        pop rdx
        push 24
        pop rcx
        mov edi, 232
        mov esi, 376
        mov r8d, 4408131
        call box
        lea rcx, [cmm_L_str_62]
        mov edi, 256
        mov esi, 380
        mov edx, 16117683
        call draw_text
        mov edi, 322
        mov esi, 410
        call present
        push 15
        pop rbx
        push 19
        pop r14
        push -1
        pop r15
        mov r13, -9223372036854775792
cmm_LBB54_3:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, r13
        jne cmm_LBB54_9
        mov r12, rax
        test r12b, 1
        je cmm_LBB54_6
        xor eax, eax
        call key_event
        and rax, -256
        cmp rax, 256
        je cmm_LBB54_9
cmm_LBB54_6:
        test r12b, 2
        je cmm_LBB54_3
        xor eax, eax
        call click_event
        lea ecx, [rax - 26214400]
        cmp ecx, -1572864
        jb cmm_LBB54_3
        and eax, 65528
        add eax, -312
        cmp eax, -80
        jb cmm_LBB54_3
cmm_LBB54_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
EventExitApp:
        push rbp
        mov rbp, rsp
        call EventStopPlaying
        mov rdx, qword[about_pid]
        test rdx, rdx
        jle cmm_LBB55_2
        push 13
        pop rdi
        push 2
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB55_2:
        xor eax, eax
        call picker_process
        test rax, rax
        je cmm_LBB55_4
        push 13
        pop rdi
        push 2
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB55_4:
        pop rbp
        jmp SaveIniConfig
key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        push 1
        pop r15
        test bl, bl
        js cmm_LBB56_6
        xor r14d, r14d
        xor eax, eax
        call modifiers
        cmp dword[deleting], 0
        je cmm_LBB56_8
        cmp ebx, 1
        je cmm_LBB56_5
        cmp ebx, 28
        jne cmm_LBB56_6
        call EventPermanentlyDeleteFile
cmm_LBB56_5:
        and dword[deleting], 0
cmm_LBB56_6:
        mov r14d, r15d
cmm_LBB56_7:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB56_8:
        cmp ebx, 1
        je cmm_LBB56_7
        cmp ebx, 19
        je cmm_LBB56_46
        cmp ebx, 23
        je cmm_LBB56_45
        cmp ebx, 24
        je cmm_LBB56_32
        cmp ebx, 25
        je cmm_LBB56_31
        cmp ebx, 28
        je cmm_LBB56_44
        cmp ebx, 31
        je cmm_LBB56_35
        cmp ebx, 50
        je cmm_LBB56_40
        cmp ebx, 57
        je cmm_LBB56_31
        cmp ebx, 339
        je cmm_LBB56_49
        cmp ebx, 60
        je cmm_LBB56_52
        cmp ebx, 61
        je cmm_LBB56_32
        cmp ebx, 62
        je cmm_LBB56_53
        cmp ebx, 327
        je cmm_LBB56_37
        cmp ebx, 328
        je cmm_LBB56_54
        cmp ebx, 329
        je cmm_LBB56_43
        cmp ebx, 331
        je cmm_LBB56_33
        cmp ebx, 333
        je cmm_LBB56_33
        cmp ebx, 335
        je cmm_LBB56_36
        cmp ebx, 336
        je cmm_LBB56_42
        cmp ebx, 337
        je cmm_LBB56_38
        cmp ebx, 59
        jne cmm_LBB56_6
        call EventShowAbout
        jmp cmm_LBB56_6
cmm_LBB56_31:
        call EventPlayAndPause
        jmp cmm_LBB56_6
cmm_LBB56_32:
        xor eax, eax
        call open_file_dialog
        jmp cmm_LBB56_6
cmm_LBB56_33:
        test al, 4
        jne cmm_LBB56_47
        xor edx, edx
        cmp ebx, 331
        sete dl
        or rdx, 2
        push 13
        pop rdi
        push 80
        pop rsi
        jmp cmm_LBB56_41
cmm_LBB56_35:
        xor byte[shuffle], 1
        jmp cmm_LBB56_6
cmm_LBB56_36:
        mov edi, dword[list]
        jmp cmm_LBB56_55
cmm_LBB56_37:
        xor edi, edi
        jmp cmm_LBB56_57
cmm_LBB56_38:
        mov eax, dword[list]
        test eax, eax
        je cmm_LBB56_6
        mov ecx, dword[list+4]
        add ecx, 22
        lea edi, [rax - 1]
        cmp ecx, eax
        cmovb edi, ecx
        jmp cmm_LBB56_57
cmm_LBB56_40:
        push 13
        pop rdi
        push 80
        pop rsi
        push 4
        pop rdx
cmm_LBB56_41:
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB56_6
cmm_LBB56_42:
        mov edi, dword[list+4]
        inc edi
        jmp cmm_LBB56_57
cmm_LBB56_43:
        mov eax, dword[list+4]
        lea ecx, [rax - 22]
        xor edi, edi
        cmp eax, 22
        cmovae edi, ecx
        jmp cmm_LBB56_57
cmm_LBB56_44:
        call EventStartPlayingSelectedItem
        jmp cmm_LBB56_6
cmm_LBB56_45:
        call EventShowTagInfo
        jmp cmm_LBB56_6
cmm_LBB56_46:
        xor byte[repeat_track], 1
        jmp cmm_LBB56_6
cmm_LBB56_47:
        cmp ebx, 331
        jne cmm_LBB56_59
        call EventPlaybackPrevious
        jmp cmm_LBB56_6
cmm_LBB56_49:
        cmp dword[list], 0
        je cmm_LBB56_58
        and eax, 3
        je cmm_LBB56_58
        mov edi, dword[list+4]
        lea rsi, [remove_path]
        call full_path
        mov dword[deleting], 1
        cmp dword[window_mode], 0
        je cmm_LBB56_6
cmm_LBB56_52:
        call EventChangeWindowMode
        jmp cmm_LBB56_6
cmm_LBB56_53:
        xor eax, eax
        call open_folder_dialog
        jmp cmm_LBB56_6
cmm_LBB56_54:
        mov edi, dword[list+4]
cmm_LBB56_55:
        test edi, edi
        je cmm_LBB56_6
        dec edi
cmm_LBB56_57:
        call select_row
        jmp cmm_LBB56_6
cmm_LBB56_58:
        call EventRemoveItemFromList
        jmp cmm_LBB56_6
cmm_LBB56_59:
        call EventPlaybackNext
        jmp cmm_LBB56_6
click:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp dword[deleting], 0
        jne cmm_LBB57_42
        mov r14d, edi
        mov ebx, edi
        shr ebx, 16
        call height
        cmp ebx, eax
        jae cmm_LBB57_42
        movzx r15d, r14w
        mov ecx, dword[window_mode]
        test ecx, ecx
        mov edx, 322
        mov esi, 128
        cmove esi, edx
        cmp r15d, esi
        jae cmm_LBB57_42
        test ecx, ecx
        je cmm_LBB57_14
        cmp r15d, 13
        ja cmm_LBB57_6
        call remember_position
        mov dword[grab_x], r15d
        mov dword[grab_y], ebx
        mov dword[dragging], 1
        jmp cmm_LBB57_42
cmm_LBB57_14:
        cmp r14d, 1179647
        ja cmm_LBB57_19
        cmp r15d, 237
        jb cmm_LBB57_19
        cmp r15d, 265
        jbe cmm_LBB57_45
        cmp r15d, 293
        ja cmm_LBB57_8
        push 13
        pop rdi
        push 15
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp cmm_call
cmm_LBB57_6:
        lea eax, [r15 - 106]
        cmp eax, 19
        ja cmm_LBB57_9
        cmp r14d, 983039
        ja cmm_LBB57_45
cmm_LBB57_8:
        mov dword[close_requested], 1
        jmp cmm_LBB57_42
cmm_LBB57_19:
        lea ecx, [r14 - 3014656]
        cmp ecx, 1376255
        ja cmm_LBB57_30
        lea eax, [r15 - 7]
        cmp eax, 38
        jbe cmm_LBB57_43
        lea eax, [r15 - 47]
        cmp eax, 40
        jbe cmm_LBB57_44
        lea eax, [r15 - 88]
        cmp eax, 38
        jbe cmm_LBB57_13
        lea eax, [r15 - 184]
        cmp eax, 22
        ja cmm_LBB57_25
        xor byte[repeat_track], 1
        jmp cmm_LBB57_42
cmm_LBB57_45:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp EventChangeWindowMode
cmm_LBB57_9:
        add r14d, -393216
        cmp r14d, 1245183
        ja cmm_LBB57_42
        lea eax, [r15 - 20]
        cmp eax, 25
        ja cmm_LBB57_11
cmm_LBB57_43:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp EventPlaybackPrevious
cmm_LBB57_30:
        cmp r14d, 4915200
        jb cmm_LBB57_42
        add eax, -20
        cmp ebx, eax
        jae cmm_LBB57_42
        mov ecx, dword[list]
        cmp r15d, 313
        jb cmm_LBB57_35
        cmp ecx, 23
        jb cmm_LBB57_35
        mov eax, 7172
        xor edx, edx
        div ecx
        cmp eax, 13
        push 12
        pop r14
        cmovae r14d, eax
        call thumb_top
        mov ecx, ebx
        sub ecx, eax
        mov eax, r14d
        shr eax, 1
        cmp ecx, r14d
        cmovb eax, ecx
        mov dword[grab_y], eax
        mov edi, ebx
        call scroll_to
        mov dword[dragging], 2
        and qword[last_click], 0
        jmp cmm_LBB57_42
cmm_LBB57_11:
        lea eax, [r15 - 46]
        cmp eax, 25
        ja cmm_LBB57_12
cmm_LBB57_44:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp EventPlayAndPause
cmm_LBB57_35:
        add ebx, -75
        push 15
        pop rsi
        mov eax, ebx
        xor edx, edx
        div esi
        mov ebx, eax
        add ebx, dword[list+8]
        cmp ebx, ecx
        jae cmm_LBB57_42
        call cmm_ticks
        mov r14, rax
        cmp ebx, dword[list+4]
        jne cmm_LBB57_40
        mov rax, qword[last_click]
        test rax, rax
        je cmm_LBB57_40
        mov rcx, r14
        sub rcx, rax
        cmp rcx, 35
        jg cmm_LBB57_40
        call EventStartPlayingSelectedItem
        xor r14d, r14d
        jmp cmm_LBB57_41
cmm_LBB57_12:
        add r15d, -72
        cmp r15d, 25
        ja cmm_LBB57_42
cmm_LBB57_13:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp EventPlaybackNext
cmm_LBB57_40:
        mov edi, ebx
        call select_row
cmm_LBB57_41:
        mov qword[last_click], r14
cmm_LBB57_42:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB57_25:
        lea eax, [r15 - 207]
        cmp eax, 23
        ja cmm_LBB57_27
        xor byte[shuffle], 1
        jmp cmm_LBB57_42
cmm_LBB57_27:
        lea eax, [r15 - 258]
        cmp eax, 21
        ja cmm_LBB57_28
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp open_file_dialog
cmm_LBB57_28:
        add r15d, -288
        cmp r15d, 21
        ja cmm_LBB57_42
        lea rdi, [cmm_L_str_63]
        lea rsi, [cmm_L_str_64]
        xor edx, edx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp launch_tool
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4104
        mov r15, rdi
        test rdi, rdi
        je cmm_LBB58_2
        lea rsi, [cmm_L_str_42]
        mov rdi, r15
        call compare
        test eax, eax
        je cmm_LBB58_44
cmm_LBB58_2:
        lea r14, [rbp - 4144]
        or dword[queued], -1
        mov byte[r14], 0
        or dword[current_playing_file_n], -1
        call cmm_ticks
        mov dword[random_state], eax
        mov rdi, r14
        call LoadIniConfig
        lea rdx, [cmm_L_str_65]
        push 13
        pop r12
        push 35
        pop rsi
        push 11
        pop rcx
        mov rdi, r12
        xor r8d, r8d
        call cmm_call
        push 72
        pop rsi
        push 1
        pop rbx
        mov rdi, r12
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call place
        test r15, r15
        je cmm_LBB58_10
        mov r12b, byte[r15]
        test r12b, r12b
        je cmm_LBB58_10
        mov rdi, r15
        call length
        cmp r12b, 34
        jne cmm_LBB58_5
        cmp eax, 2
        jb cmm_LBB58_5
        lea ecx, [rax - 1]
        cmp byte[r15 + rcx], 34
        jne cmm_LBB58_5
        add eax, -2
        cmp eax, 4095
        ja cmm_LBB58_5
        inc r15
        mov r12d, eax
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        call memcpy
        mov byte[rbp + r12 - 4144], 0
        jmp cmm_LBB58_11
cmm_LBB58_10:
        cmp byte[rbp - 4144], 0
        jne cmm_LBB58_11
        jmp cmm_LBB58_12
cmm_LBB58_5:
        mov r14, r15
cmm_LBB58_11:
        mov rdi, r14
        call EventOpenFolder
cmm_LBB58_12:
        push 15
        pop r14
        mov r15, -9223372036854775792
        push 50
        pop r12
cmm_LBB58_13:
        call draw_window
cmm_LBB58_14:
        xor eax, eax
        call picked_file
        mov r13, rax
        test rax, rax
        je cmm_LBB58_16
        and dword[dragging], 0
        mov rdi, r13
        call EventOpenFolder
cmm_LBB58_16:
        mov rdi, qword[about_pid]
        test rdi, rdi
        jle cmm_LBB58_19
        call child_status
        cmp rax, -12
        je cmm_LBB58_19
        and qword[about_pid], 0
cmm_LBB58_19:
        call EventCheckSongFinished
        test r13, r13
        jne cmm_LBB58_21
        test eax, eax
        je cmm_LBB58_22
cmm_LBB58_21:
        call draw_window
cmm_LBB58_22:
        xor eax, eax
        call picker_process
        mov r8, qword[player_run_id]
        test r8, r8
        cmove r8, rax
        setne cl
        test r8, r8
        jne cmm_LBB58_24
        mov r8, qword[about_pid]
cmm_LBB58_24:
        xor esi, esi
        test r8, r8
        setne sil
        shl esi, 8
        or rsi, 63
        test rax, rax
        setne al
        and cl, al
        movzx edx, cl
        dec rdx
        or rdx, 10
        cmp dword[dragging], 0
        cmovne rdx, rbx
        mov rdi, r14
        xor ecx, ecx
        call cmm_call
        test rax, r15
        jne cmm_LBB58_43
        mov r13, rax
        test r13b, 1
        je cmm_LBB58_27
        xor eax, eax
        call key_event
        shr rax, 8
        mov edi, eax
        call key
        test eax, eax
        je cmm_LBB58_43
cmm_LBB58_27:
        cmp dword[dragging], 0
        je cmm_LBB58_30
        call EventDragWindow
        test eax, eax
        je cmm_LBB58_30
        call draw_window
cmm_LBB58_30:
        test r13b, 6
        je cmm_LBB58_36
        xor eax, eax
        call pointer_event
        bt rax, 40
        jb cmm_LBB58_32
        bt rax, 41
        jae cmm_LBB58_36
        cmp dword[deleting], 0
        jne cmm_LBB58_36
        call EventShowAbout
        jmp cmm_LBB58_36
cmm_LBB58_32:
        mov edi, eax
        call click
cmm_LBB58_36:
        cmp dword[close_requested], 0
        jne cmm_LBB58_43
        test r13b, 8
        je cmm_LBB58_42
        push 13
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp dword[deleting], 0
        jne cmm_LBB58_42
        cmp dword[window_mode], 0
        jne cmm_LBB58_42
        mov ecx, dword[list]
        test ecx, ecx
        je cmm_LBB58_42
        mov edx, dword[list+4]
        sub rdx, rax
        lea eax, [rcx - 1]
        cmp rdx, rcx
        mov edi, edx
        cmovge edi, eax
        test rdx, rdx
        mov eax, 0
        cmovs edi, eax
        call select_row
cmm_LBB58_42:
        test r13b, 43
        je cmm_LBB58_14
        jmp cmm_LBB58_13
cmm_LBB58_43:
        call EventExitApp
        add rsp, 4104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB58_44:
        add rsp, 4104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawAboutWindow
cmm_L_str:
        db 46,109,112,51,0
cmm_L_str_1:
        db 46,119,97,118,0
cmm_L_str_2:
        db 46,120,109,0
cmm_L_str_3:
        db 67,111,117,108,100,32,110,111,116,32,112,108,97,121,32,116,104,105,115,32,102,105,108,101,0
cmm_L_str_4:
        db 45,104,32,0
cmm_L_str_5:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,65,67,57,55,115,110,100,0
cmm_L_str_6:
        db 47,83,89,83,47,77,69,68,73,65,47,65,67,57,55,83,78,68,0
cmm_L_str_7:
        db 47,80,82,79,71,82,65,77,83,47,65,67,57,55,83,78,68,46,66,73,78,0
cmm_L_str_8:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,65,67,57,55,115,110,100,0
        align 16
app_ini:
        db 47,83,89,83,47,83,69,84,84,73,78,71,83,47,65,80,80,46,73,78,73,0
cmm_L_str_9:
        db 80,105,120,105,101,0
cmm_L_str_10:
        db 108,97,115,116,95,102,111,108,100,101,114,0
cmm_L_str_11:
        db 119,105,110,100,111,119,95,109,111,100,101,0
cmm_L_str_12:
        db 119,105,110,95,120,95,110,111,114,109,97,108,0
cmm_L_str_13:
        db 119,105,110,95,121,95,110,111,114,109,97,108,0
cmm_L_str_14:
        db 119,105,110,95,120,95,115,109,97,108,108,0
cmm_L_str_15:
        db 119,105,110,95,121,95,115,109,97,108,108,0
        align 4
cmm_Lreltable_SaveIniConfig:
        dd cmm_L_str_11-cmm_Lreltable_SaveIniConfig
        dd cmm_L_str_12-cmm_Lreltable_SaveIniConfig
        dd cmm_L_str_13-cmm_Lreltable_SaveIniConfig
        dd cmm_L_str_14-cmm_Lreltable_SaveIniConfig
        dd cmm_L_str_15-cmm_Lreltable_SaveIniConfig
cmm_L_str_16:
        db 1 dup 0
        align 16
settings_prefix:
        db 91,80,105,120,105,101,93,10,108,97,115,116,95,102,111,108,100,101,114,61,0
cmm_L_str_17:
        db 99,111,109,112,97,99,116,61,0
cmm_L_str_18:
        db 119,105,110,95,120,95,110,111,114,109,97,108,61,0
cmm_L_str_19:
        db 119,105,110,95,121,95,110,111,114,109,97,108,61,0
cmm_L_str_20:
        db 119,105,110,95,120,95,115,109,97,108,108,61,0
cmm_L_str_21:
        db 119,105,110,95,121,95,115,109,97,108,108,61,0
        align 16
settings:
        db 47,83,69,84,84,73,78,71,83,47,80,73,88,73,69,46,73,78,73,0
cmm_L_str_22:
        db 99,111,109,112,97,99,116,0
cmm_L_str_23:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
cmm_L_str_24:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,101,118,101,114,121,32,101,110,116,114,121,0
cmm_L_str_25:
        db 78,111,32,115,117,112,112,111,114,116,101,100,32,97,117,100,105,111,32,102,105,108,101,115,0
cmm_L_str_26:
        db 80,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,0
cmm_L_str_27:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,112,97,116,104,0
cmm_L_str_28:
        db 79,112,101,110,32,97,110,32,77,80,51,44,32,87,65,86,32,111,114,32,88,77,32,102,105,108,101,0
cmm_L_str_29:
        db 70,105,108,101,32,110,97,109,101,32,105,115,32,116,111,111,32,108,111,110,103,0
cmm_L_str_30:
        db 85,115,101,32,97,110,32,97,98,115,111,108,117,116,101,32,102,105,108,101,32,112,97,116,104,0
cmm_L_str_31:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,102,111,108,100,101,114,0
cmm_L_str_32:
        db 67,111,117,108,100,32,110,111,116,32,100,101,108,101,116,101,32,102,105,108,101,0
cmm_L_str_33:
        db 47,83,89,83,47,77,69,68,73,65,47,77,80,51,73,78,70,79,0
cmm_L_str_34:
        db 47,80,82,79,71,82,65,77,83,47,77,80,51,73,78,70,79,46,66,73,78,0
cmm_L_str_35:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,102,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
cmm_L_str_36:
        db 32,98,121,116,101,115,0
cmm_L_str_37:
        db 62,0
cmm_L__const_draw_window_level:
        db 86,111,108,117,109,101,32,48,48,47,49,48,0
cmm_L_str_38:
        db 68,101,108,101,116,101,32,102,105,108,101,63,32,69,110,116,101,114,32,47,32,69,115,99,0
cmm_L_str_39:
        db 77,117,116,101,100,0
cmm_L_str_40:
        db 47,83,89,83,47,77,69,68,73,65,47,80,73,88,73,69,0
cmm_L_str_41:
        db 47,80,82,79,71,82,65,77,83,47,80,73,88,73,69,46,66,73,78,0
cmm_L_str_42:
        db 45,45,97,98,111,117,116,0
cmm_L_str_43:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,104,101,108,112,0
        align 4
reltable.DrawAboutWindow:
        dd cmm_L_str_44-reltable.DrawAboutWindow
        dd cmm_L_str_45-reltable.DrawAboutWindow
        dd cmm_L_str_16-reltable.DrawAboutWindow
        dd cmm_L_str_46-reltable.DrawAboutWindow
        dd cmm_L_str_47-reltable.DrawAboutWindow
        dd cmm_L_str_48-reltable.DrawAboutWindow
        dd cmm_L_str_49-reltable.DrawAboutWindow
        dd cmm_L_str_50-reltable.DrawAboutWindow
        dd cmm_L_str_51-reltable.DrawAboutWindow
        dd cmm_L_str_52-reltable.DrawAboutWindow
        dd cmm_L_str_53-reltable.DrawAboutWindow
        dd cmm_L_str_54-reltable.DrawAboutWindow
        dd cmm_L_str_55-reltable.DrawAboutWindow
        dd cmm_L_str_56-reltable.DrawAboutWindow
        dd cmm_L_str_57-reltable.DrawAboutWindow
        dd cmm_L_str_58-reltable.DrawAboutWindow
        dd cmm_L_str_16-reltable.DrawAboutWindow
        dd cmm_L_str_59-reltable.DrawAboutWindow
cmm_L_str_44:
        db 65,32,116,105,110,121,32,109,117,115,105,99,32,102,111,108,100,101,114,32,112,108,97,121,101,114,46,0
cmm_L_str_45:
        db 83,117,112,112,111,114,116,115,32,77,80,51,44,32,87,65,86,32,97,110,100,32,88,77,46,0
cmm_L_str_46:
        db 79,32,47,32,70,51,32,32,32,32,32,32,32,79,112,101,110,32,102,105,108,101,0
cmm_L_str_47:
        db 70,52,32,32,32,32,32,32,32,32,32,32,32,79,112,101,110,32,102,111,108,100,101,114,0
cmm_L_str_48:
        db 83,112,97,99,101,32,47,32,80,32,32,32,32,80,108,97,121,32,111,114,32,115,116,111,112,0
cmm_L_str_49:
        db 69,110,116,101,114,32,32,32,32,32,32,32,32,80,108,97,121,32,115,101,108,101,99,116,101,100,32,116,114,97,99,107,0
cmm_L_str_50:
        db 67,116,114,108,43,65,114,114,111,119,115,32,32,80,114,101,118,105,111,117,115,32,47,32,110,101,120,116,32,116,114,97,99,107,0
cmm_L_str_51:
        db 76,101,102,116,32,47,32,82,105,103,104,116,32,65,100,106,117,115,116,32,118,111,108,117,109,101,0
cmm_L_str_52:
        db 68,101,108,101,116,101,32,32,32,32,32,32,32,82,101,109,111,118,101,32,102,114,111,109,32,108,105,115,116,0
cmm_L_str_53:
        db 83,104,105,102,116,43,68,101,108,101,116,101,32,68,101,108,101,116,101,32,102,105,108,101,0
cmm_L_str_54:
        db 73,32,32,32,32,32,32,32,32,32,32,32,32,70,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
cmm_L_str_55:
        db 82,32,32,32,32,32,32,32,32,32,32,32,32,82,101,112,101,97,116,32,116,114,97,99,107,0
cmm_L_str_56:
        db 83,32,32,32,32,32,32,32,32,32,32,32,32,83,104,117,102,102,108,101,0
cmm_L_str_57:
        db 77,32,32,32,32,32,32,32,32,32,32,32,32,77,117,116,101,0
cmm_L_str_58:
        db 70,50,32,32,32,32,32,32,32,32,32,32,32,83,119,105,116,99,104,32,112,108,97,121,101,114,32,115,105,122,101,0
cmm_L_str_59:
        db 107,111,108,105,98,114,105,45,110,46,111,114,103,32,38,32,97,115,112,101,114,111,46,112,114,111,0
cmm_L_str_60:
        db 65,98,111,117,116,32,80,105,120,105,101,0
cmm_L_str_61:
        db 80,105,120,105,101,32,80,108,97,121,101,114,32,118,50,46,57,53,32,70,105,110,97,108,0
cmm_L_str_62:
        db 67,111,111,108,0
cmm_L_str_63:
        db 47,83,89,83,47,64,86,79,76,85,77,69,0
cmm_L_str_64:
        db 47,80,82,79,71,82,65,77,83,47,86,79,76,85,77,69,46,66,73,78,0
cmm_L_str_65:
        db 80,105,120,105,101,32,65,117,100,105,111,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
buf:
        dq 0
        align 16
files_mas:
        rb 4000
        align 4
current_playing_file_n:
        dd 0
        align 4
list:
        rb 12
        align 16
work_folder:
        rb 4096
        align 4
window_mode:
        dd 0
        align 4
placed_size:
        dd 0
        align 4
window_x:
        rb 8
        align 4
window_y:
        rb 8
        align 4
dragging:
        dd 0
        align 4
queued:
        dd 0
        align 8
player_run_id:
        dq 0
        align 4
stop_requested:
        dd 0
        align 4
random_state:
        dd 0
        align 4
shuffle:
        dd 0
        align 4
repeat_track:
        dd 0
        align 8
status:
        rb 8
        align 16
config:
        rb 65536
        align 4
AddEntry.slots:
        rb 4
        align 8
folder_generation:
        dq 0
        align 16
remove_path:
        rb 4096
        align 16
detail:
        rb 40
        align 4
grab_y:
        dd 0
        align 4
grab_x:
        dd 0
        align 4
deleting:
        dd 0
        align 8
about_pid:
        dq 0
        align 4
close_requested:
        dd 0
        align 8
last_click:
        dq 0
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
