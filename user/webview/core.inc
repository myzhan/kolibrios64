; Generated native x86-64 assembly.
cookies_save:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 64], ecx
        mov qword[rbp - 80], rdi
        mov qword[rbp - 56], rsi
        lea eax, [rsi + 5]
        mov dword[rbp - 44], eax
        push 1
        pop r11
        push 5
        pop r9
        xor eax, eax
        lea rcx, [cmm_L_str_4]
        mov rbx, r8
cmm_LBB0_1:
        movzx r10d, byte[rbx]
        lea esi, [r10 - 48]
        cmp sil, 10
        jb cmm_LBB0_6
        mov esi, r10d
        or esi, 32
        add esi, -97
        cmp esi, 26
        jb cmm_LBB0_6
        xor esi, esi
cmm_LBB0_4:
        cmp rsi, 15
        je cmm_LBB0_7
        movsx edi, byte[rsi + rcx]
        inc rsi
        cmp edi, r10d
        jne cmm_LBB0_4
cmm_LBB0_6:
        inc rbx
        inc r11d
        inc dword[rbp - 44]
        inc r9d
        inc rax
        jmp cmm_LBB0_1
cmm_LBB0_7:
        sub rbx, r8
        sete cl
        cmp r10d, 61
        setne sil
        or sil, cl
        jne cmm_LBB0_60
        mov qword[rbp - 72], rdx
        inc rbx
        xor ecx, ecx
cmm_LBB0_9:
        movzx r12d, byte[r8 + rax + 1]
        test r12d, r12d
        je cmm_LBB0_13
        cmp r12d, 59
        je cmm_LBB0_13
        lea edx, [r12 - 127]
        cmp dl, -95
        jb cmm_LBB0_60
        inc dword[rbp - 44]
        inc r9d
        dec ecx
        inc rax
        jmp cmm_LBB0_9
cmm_LBB0_13:
        mov dword[rbp - 60], r11d
        mov r11d, r9d
        lea rdx, [rax + 1]
        mov esi, edx
        mov qword[rbp - 128], rbx
        mov edx, ebx
        mov qword[rbp - 112], rdx
        push -5
        pop r10
        sub r10d, eax
        lea r13, [rax + r8]
        inc r13
        xor r9d, r9d
cmm_LBB0_14:
        mov rdi, rsi
        mov ebx, r10d
        mov edx, r9d
        mov eax, ecx
        cmp rsi, qword[rbp - 112]
        jbe cmm_LBB0_16
        lea rsi, [rdi - 1]
        lea r10d, [rbx + 1]
        lea r9d, [rdx + 1]
        lea ecx, [rax + 1]
        cmp byte[r8 + rdi - 1], 32
        je cmm_LBB0_14
cmm_LBB0_16:
        cmp rdi, 4086
        ja cmm_LBB0_60
        sub r11d, edx
        add r11d, -4
        mov dword[rbp - 96], r11d
        neg ebx
        sub dword[rbp - 44], edx
        xor ecx, ecx
        test eax, eax
        sete cl
        mov dword[rbp - 48], ecx
        mov r15, 2882303765812085249
        mov qword[rbp - 104], r8
        mov qword[rbp - 88], rbx
cmm_LBB0_18:
        test r12b, r12b
        je cmm_LBB0_49
        lea rbx, [r13 + 1]
        add r13, 2
        mov r14, r13
cmm_LBB0_20:
        movzx r12d, byte[rbx]
        cmp r12d, 9
        je cmm_LBB0_71
        cmp r12d, 32
        jne cmm_LBB0_22
cmm_LBB0_71:
        inc rbx
        inc r14
        jmp cmm_LBB0_20
cmm_LBB0_22:
        mov r13, rbx
cmm_LBB0_23:
        cmp r12b, 61
        ja cmm_LBB0_25
        movzx eax, r12b
        bt r15, rax
        jb cmm_LBB0_26
cmm_LBB0_25:
        mov r12b, byte[r13 + 1]
        inc r13
        inc r14
        jmp cmm_LBB0_23
cmm_LBB0_26:
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [cmm_L_str]
        call cookie_attribute
        test eax, eax
        jne cmm_LBB0_60
        mov rdi, rbx
        mov rsi, r13
        lea rdx, [cmm_L_str_1]
        call cookie_attribute
        mov rbx, qword[rbp - 88]
cmm_LBB0_28:
        cmp r12b, 32
        je cmm_LBB0_30
        movzx ecx, r12b
        cmp ecx, 9
        jne cmm_LBB0_31
cmm_LBB0_30:
        mov r12b, byte[r13 + 1]
        inc r13
        inc r14
        jmp cmm_LBB0_28
cmm_LBB0_31:
        test eax, eax
        je cmm_LBB0_46
        cmp r12b, 61
        jne cmm_LBB0_46
cmm_LBB0_33:
        movzx eax, byte[r14]
        cmp eax, 32
        je cmm_LBB0_35
        cmp eax, 9
        jne cmm_LBB0_36
cmm_LBB0_35:
        inc r14
        jmp cmm_LBB0_33
cmm_LBB0_36:
        lea r13, [r14 + 1]
        cmp al, 45
        cmovne r13, r14
        xor edx, edx
        xor ecx, ecx
cmm_LBB0_37:
        mov r12b, byte[r13 + rdx]
        lea esi, [r12 - 48]
        cmp sil, 10
        jae cmm_LBB0_38
        xor esi, esi
        cmp r12b, 48
        setne sil
        or ecx, esi
        inc rdx
        jmp cmm_LBB0_37
cmm_LBB0_38:
        add r13, rdx
cmm_LBB0_39:
        cmp r12b, 32
        je cmm_LBB0_41
        movzx esi, r12b
        cmp esi, 9
        jne cmm_LBB0_42
cmm_LBB0_41:
        mov r12b, byte[r13 + 1]
        inc r13
        jmp cmm_LBB0_39
cmm_LBB0_42:
        test rdx, rdx
        je cmm_LBB0_46
        test r12b, r12b
        je cmm_LBB0_45
        cmp esi, 59
        jne cmm_LBB0_46
cmm_LBB0_45:
        test ecx, ecx
        mov ecx, dword[rbp - 48]
        push 1
        pop rdx
        cmove ecx, edx
        cmp al, 45
        cmove ecx, edx
        mov dword[rbp - 48], ecx
        jmp cmm_LBB0_46
cmm_LBB0_48:
        mov r12b, byte[r13 + 1]
        inc r13
cmm_LBB0_46:
        test r12b, r12b
        je cmm_LBB0_18
        movzx eax, r12b
        cmp eax, 59
        je cmm_LBB0_18
        jmp cmm_LBB0_48
cmm_LBB0_49:
        xor ecx, ecx
        mov r12, qword[rbp - 72]
cmm_LBB0_50:
        mov eax, ecx
        inc ecx
        inc dword[rbp - 44]
        inc ebx
        cmp byte[r12 + rax], 0
        jne cmm_LBB0_50
        mov dword[rbp - 92], ecx
        mov qword[rbp - 120], rax
        mov r14d, dword[rbp - 60]
        xor r8d, r8d
        mov qword[rbp - 88], rbx
        mov r15, qword[rbp - 80]
cmm_LBB0_52:
        mov r13d, r8d
        cmp r8d, dword[rbp - 56]
        jae cmm_LBB0_53
        mov rsi, r12
        lea r12, [r15 + r13]
        mov rdi, r12
        mov edx, dword[rbp - 64]
        mov ebx, r8d
        call cookie_of_host
        mov r8d, ebx
        movzx ecx, word[r15 + r13]
        mov rbx, qword[rbp - 88]
        test rax, rax
        je cmm_LBB0_70
        add r12, rcx
        sub r12, rax
        cmp r12, qword[rbp - 112]
        jl cmm_LBB0_70
        xor edx, edx
        mov rdi, qword[rbp - 104]
cmm_LBB0_64:
        cmp r14, rdx
        je cmm_LBB0_65
        mov sil, byte[rax + rdx]
        cmp sil, byte[rdi + rdx]
        jne cmm_LBB0_66
        inc rdx
        jmp cmm_LBB0_64
cmm_LBB0_65:
        mov eax, dword[rbp - 60]
        mov edx, eax
cmm_LBB0_66:
        cmp edx, dword[rbp - 128]
        je cmm_LBB0_67
cmm_LBB0_70:
        add r8d, ecx
        mov r12, qword[rbp - 72]
        jmp cmm_LBB0_52
cmm_LBB0_53:
        xor ecx, ecx
        jmp cmm_LBB0_54
cmm_LBB0_67:
        mov r12, qword[rbp - 72]
cmm_LBB0_54:
        cmp dword[rbp - 48], 0
        jne cmm_LBB0_56
        mov eax, dword[rbp - 44]
        sub eax, ecx
        cmp eax, 16384
        ja cmm_LBB0_60
cmm_LBB0_56:
        test ecx, ecx
        je cmm_LBB0_58
        mov rax, qword[rbp - 56]
        sub eax, ecx
        add r13, qword[rbp - 80]
        mov esi, ecx
        add rsi, r13
        mov qword[rbp - 56], rax
        mov edx, eax
        sub edx, r8d
        mov rdi, r13
        call cookie_copy
cmm_LBB0_58:
        cmp dword[rbp - 48], 0
        jne cmm_LBB0_60
        mov r14, qword[rbp - 56]
        mov eax, r14d
        mov rdx, qword[rbp - 80]
        lea r15, [rdx + rax]
        lea rdi, [rdx + rax]
        add rdi, 4
        mov byte[rdi - 4], bl
        mov byte[rdx + rax + 1], bh
        mov ecx, dword[rbp - 64]
        mov byte[rdi - 2], cl
        mov byte[rdx + rax + 3], ch
        mov rsi, r12
        mov edx, dword[rbp - 92]
        call cookie_copy
        mov rax, qword[rbp - 120]
        lea rdi, [rax + r15]
        add rdi, 5
        mov rsi, qword[rbp - 104]
        mov edx, dword[rbp - 96]
        call cookie_copy
        add r14d, ebx
        mov qword[rbp - 56], r14
cmm_LBB0_60:
        mov rax, qword[rbp - 56]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cookie_attribute:
        push rbp
        mov rbp, rsp
cmm_LBB1_1:
        movsx ecx, byte[rdx]
        xor eax, eax
        test ecx, ecx
        je cmm_LBB1_4
        cmp rdi, rsi
        je cmm_LBB1_5
        movzx r8d, byte[rdi]
        inc rdi
        or r8d, 32
        inc rdx
        cmp r8d, ecx
        je cmm_LBB1_1
        jmp cmm_LBB1_5
cmm_LBB1_4:
        cmp rdi, rsi
        sete al
cmm_LBB1_5:
        pop rbp
        ret
cookie_of_host:
        movzx eax, word[rdi + 2]
        cmp edx, eax
        jne cmm_LBB2_1
        push rbp
        mov rbp, rsp
        add rdi, 5
        xor eax, eax
cmm_LBB2_4:
        mov cl, byte[rsi]
        test cl, cl
        je cmm_LBB2_6
        inc rsi
        cmp byte[rdi - 1], cl
        lea rdi, [rdi + 1]
        je cmm_LBB2_4
        jmp cmm_LBB2_7
cmm_LBB2_1:
        xor eax, eax
        ret
cmm_LBB2_6:
        xor eax, eax
        cmp byte[rdi - 1], 0
        cmove rax, rdi
cmm_LBB2_7:
        pop rbp
        ret
cookie_copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
cmm_LBB3_1:
        cmp eax, ecx
        je cmm_LBB3_3
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp cmm_LBB3_1
cmm_LBB3_3:
        pop rbp
        ret
cookies_request:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 44], ecx
        mov qword[rbp - 88], rdx
        mov r14, rdi
        mov eax, esi
        add rax, rdi
        mov qword[rbp - 96], rax
        mov r12, r8
        mov qword[rbp - 56], r8
cmm_LBB4_1:
        xor eax, eax
        mov qword[rbp - 72], r12
        sub r12, r8
        sete al
        lea eax, [8*rax + 2]
        mov qword[rbp - 64], rax
        add rax, r12
        mov qword[rbp - 80], rax
        mov r12, r14
cmm_LBB4_2:
        cmp r12, qword[rbp - 96]
        jae cmm_LBB4_6
        mov rdi, r12
        mov rsi, qword[rbp - 88]
        mov edx, dword[rbp - 44]
        call cookie_of_host
        movzx r14d, word[r12]
        add r14, r12
        mov r12, r14
        test rax, rax
        je cmm_LBB4_2
        mov rbx, rax
        mov r13, r14
        sub r13, rax
        mov r15d, r13d
        mov rax, qword[rbp - 80]
        add rax, r15
        mov r12, r14
        cmp rax, 4096
        jg cmm_LBB4_2
        mov r12, qword[rbp - 72]
        cmp r12, qword[rbp - 56]
        lea rsi, [cmm_L_str_3]
        lea rax, [cmm_L_str_2]
        cmove rsi, rax
        mov rdi, r12
        mov rdx, qword[rbp - 64]
        call cookie_copy
        add r12, qword[rbp - 64]
        mov rdi, r12
        mov rsi, rbx
        mov edx, r13d
        call cookie_copy
        mov r8, qword[rbp - 56]
        add r12, r15
        jmp cmm_LBB4_1
cmm_LBB4_6:
        mov rax, qword[rbp - 72]
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
GetTabWidth:
        push rbp
        mov rbp, rsp
        mov eax, 149
        cmp edi, 5
        je cmm_LBB5_3
        imul ecx, edi, 220
        add ecx, 20
        mov eax, 220
        cmp ecx, 748
        jb cmm_LBB5_3
        mov eax, 726
        xor edx, edx
        div edi
cmm_LBB5_3:
        pop rbp
        ret
TabPrepare:
        mov eax, dword[rdi + 20]
        xor ecx, ecx
        cmp eax, 4
        jbe cmm_LBB6_2
        xor eax, eax
        ret
cmm_LBB6_2:
        push rbp
        mov rbp, rsp
        imul eax, esi
        add rax, qword[rdi]
        mov edx, esi
        add rdx, -8
cmm_LBB6_3:
        mov ecx, ecx
        cmp rdx, rcx
        jbe cmm_LBB6_4
        mov byte[rax + rcx], 0
        inc ecx
        jmp cmm_LBB6_3
cmm_LBB6_4:
        pop rbp
        ret
TabActivate:
        push rbp
        mov rbp, rsp
        cmp edx, dword[rdi + 20]
        jne cmm_LBB7_2
        lea eax, [rdx + 1]
        mov dword[rdi + 20], eax
cmm_LBB7_2:
        mov dword[rdi + 16], edx
        imul esi, edx
        add rsi, qword[rdi]
        mov qword[rdi + 8], rsi
        pop rbp
        ret
EventTabClick:
        push rbp
        mov rbp, rsp
        test ecx, ecx
        sete cl
        add edx, -2
        cmp edx, 3
        setb dl
        xor eax, eax
        test cl, dl
        jne cmm_LBB8_3
        cmp esi, dword[rdi + 20]
        jae cmm_LBB8_3
        xor eax, eax
        cmp esi, dword[rdi + 16]
        setne al
cmm_LBB8_3:
        pop rbp
        ret
EventTabClose:
        push rbp
        mov rbp, rsp
        push rbx
        lea eax, [rsi - 8]
        mov ecx, edx
        imul ecx, esi
        add rcx, qword[rdi]
        mov r8, qword[rax + rcx]
        mov r9d, dword[rdi + 20]
        dec r9d
        mov dword[rdi + 20], r9d
        sub r9d, edx
        imul r9d, esi
        mov r10d, esi
        xor r11d, r11d
cmm_LBB9_1:
        cmp r9, r11
        je cmm_LBB9_2
        lea ebx, [r10 + r11]
        mov bl, byte[rcx + rbx]
        mov byte[rcx + r11], bl
        inc r11
        jmp cmm_LBB9_1
cmm_LBB9_2:
        add rcx, r9
        mov qword[rax + rcx], r8
        mov ecx, dword[rdi + 16]
        cmp ecx, edx
        seta r8b
        mov eax, dword[rdi + 20]
        cmp ecx, eax
        sete r9b
        or r9b, r8b
        movzx r9d, r9b
        mov r8d, ecx
        sub r8d, r9d
        cmp r8d, eax
        jne cmm_LBB9_4
        inc eax
        mov dword[rdi + 20], eax
cmm_LBB9_4:
        xor eax, eax
        cmp ecx, edx
        sete al
        mov dword[rdi + 16], r8d
        imul esi, r8d
        add rsi, qword[rdi]
        mov qword[rdi + 8], rsi
        pop rbx
        pop rbp
        ret
HandleParam:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        cmp eax, 1970238253
        je cmm_LBB10_5
        cmp eax, 2003136045
        jne cmm_LBB10_7
        cmp byte[rdi + 4], 32
        jne cmm_LBB10_7
        add rdi, 5
        jmp cmm_LBB10_4
cmm_LBB10_5:
        cmp dword[rdi + 4], 543515506
        jne cmm_LBB10_7
        add rdi, 8
        lea rax, [source_mode]
        mov byte[rax], 1
cmm_LBB10_4:
        push 1
        pop rsi
        jmp cmm_LBB10_8
cmm_LBB10_7:
        cmp al, 1
        push 2
        pop rsi
        sbb esi, 0
cmm_LBB10_8:
        cmp byte[rdi], 0
        jne cmm_LBB10_10
        lea rdi, [home_uri]
cmm_LBB10_10:
        pop rbp
        jmp wv_browser_launch
Loading:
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
StopLoading:
        push rbp
        mov rbp, rsp
        call wv_release_download
        lea rax, [asset_mode]
        mov byte[rax], 0
        lea rax, [assets_paused]
        lea rcx, [phase]
        and dword[rcx], 0
        mov byte[rax], 1
        lea rax, [cancelled]
        lea rcx, [message]
        mov qword[rcx], rax
        pop rbp
        ret
ReloadPage:
        push rbp
        mov rbp, rsp
        lea rax, [cache_refresh]
        mov byte[rax], 1
        call wv_remember_scroll
        pop rbp
        jmp wv_load_with_cache_policy
EventRefreshPage:
        push rbp
        mov rbp, rsp
        lea rax, [phase]
        mov eax, dword[rax]
        add eax, -5
        cmp eax, -3
        jae cmm_LBB14_1
        pop rbp
        jmp ReloadPage
cmm_LBB14_1:
        pop rbp
        jmp StopLoading
EventClearCache:
        push rbp
        mov rbp, rsp
        push 3
        pop rdi
        call wv_disk_cache
        call wv_cache_clear
        lea rax, [popup]
        mov byte[rax], 0
        call wv_notify_cache_clear
        pop rbp
        jmp EventRefreshPage
EventSetSmallFont:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        lea rax, [popup]
        mov byte[rax], 0
        lea rax, [font_compact]
        cmp byte[rax], dil
        je cmm_LBB16_10
        mov byte[rax], dil
        call wv_persist_page_font
        lea rax, [document_ready]
        cmp byte[rax], 0
        je cmm_LBB16_10
        lea r15, [total_glyphs]
        mov ebx, dword[r15]
        lea r14, [records]
        mov rax, qword[r14]
        lea r12, [scroll_y]
        mov ecx, dword[r12]
        imul rdx, rbx, 20
        xor esi, esi
        xor edi, edi
cmm_LBB16_3:
        cmp rdx, rsi
        je cmm_LBB16_6
        mov r8d, esi
        and r8d, -4
        cmp dword[rax + r8 + 4], ecx
        jae cmm_LBB16_5
        inc edi
        add rsi, 20
        jmp cmm_LBB16_3
cmm_LBB16_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB16_5:
        mov ebx, edi
cmm_LBB16_6:
        call wv_layout_document
        mov edi, dword[r12]
        test edi, edi
        je cmm_LBB16_9
        cmp ebx, dword[r15]
        jae cmm_LBB16_9
        mov rax, qword[r14]
        imul ecx, ebx, 20
        mov edi, dword[rcx + rax + 4]
cmm_LBB16_9:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp wv_set_scroll
EventOpenDialog:
        push rbp
        mov rbp, rsp
        lea rax, [alt_down]
        xor ecx, ecx
        mov byte[rax], cl
        lea rax, [control_down]
        mov byte[rax], cl
        lea rax, [shift_down]
        and dword[rax], 0
        pop rbp
        jmp wv_open_file_dialog
EventSearchWeb:
        push rbp
        mov rbp, rsp
        lea rax, [address]
        cmp byte[rax], 0
        je cmm_LBB18_7
        lea rax, [search_engine]
        mov cl, byte[rax]
        test cl, cl
        je cmm_LBB18_5
        xor edi, edi
        lea rdx, [next_url]
cmm_LBB18_3:
        test cl, cl
        je cmm_LBB18_8
        mov esi, edi
        mov byte[rdx + rsi], cl
        inc edi
        mov cl, byte[rax + rdi]
        jmp cmm_LBB18_3
cmm_LBB18_8:
        call wv_encode_search
        test eax, eax
        je cmm_LBB18_9
        lea rdi, [next_url]
        xor esi, esi
        pop rbp
        jmp wv_navigate_with_mode
cmm_LBB18_5:
        lea rax, [search_disabled]
        jmp cmm_LBB18_6
cmm_LBB18_9:
        lea rax, [address_limit]
cmm_LBB18_6:
        lea rcx, [message]
        mov qword[rcx], rax
cmm_LBB18_7:
        pop rbp
        ret
IsAddress:
        lea rcx, [address]
        mov al, byte[rcx]
        cmp al, 47
        jne cmm_LBB19_2
        push 2
        pop rax
        ret
cmm_LBB19_2:
        xor edx, edx
        push 1
        pop rsi
        mov edi, esi
cmm_LBB19_3:
        test al, al
        je cmm_LBB19_8
        movzx r9d, al
        cmp r9d, 32
        je cmm_LBB19_12
        mov r8d, edi
        cmp r9d, 58
        je cmm_LBB19_6
        and al, -2
        cmp al, 46
        cmove edx, esi
        mov al, byte[rcx + r8]
        inc edi
        jmp cmm_LBB19_3
cmm_LBB19_8:
        push 1
        pop rax
        test edx, edx
        je cmm_LBB19_9
cmm_LBB19_13:
        ret
cmm_LBB19_6:
        mov al, byte[rcx + r8]
        add al, -48
        cmp al, 10
        push 2
        pop rax
        sbb eax, 0
        ret
cmm_LBB19_9:
        push rbp
        mov rbp, rsp
        xor edx, edx
        lea rsi, [local_host]
        pop rbp
cmm_LBB19_10:
        cmp rdx, 10
        je cmm_LBB19_13
        mov dil, byte[rcx + rdx]
        cmp dil, byte[rsi + rdx]
        lea rdx, [rdx + 1]
        je cmm_LBB19_10
cmm_LBB19_12:
        xor eax, eax
        ret
EventSubmitOmnibox:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rbx, [address]
        mov r14b, byte[rbx]
        test r14b, r14b
        je cmm_LBB20_9
        call IsAddress
        test eax, eax
        je cmm_LBB20_10
        cmp eax, 2
        jne cmm_LBB20_3
        lea rdi, [address]
        jmp cmm_LBB20_12
cmm_LBB20_10:
        pop rbx
        pop r14
        pop rbp
        jmp EventSearchWeb
cmm_LBB20_3:
        xor eax, eax
        lea rcx, [http_prefix]
        lea rdi, [next_url]
cmm_LBB20_4:
        cmp rax, 7
        je cmm_LBB20_5
        mov dl, byte[rcx + rax]
        mov byte[rdi + rax], dl
        inc rax
        jmp cmm_LBB20_4
cmm_LBB20_5:
        xor eax, eax
cmm_LBB20_6:
        test r14b, r14b
        je cmm_LBB20_15
        cmp eax, 4088
        je cmm_LBB20_8
        mov byte[rdi + rax + 7], r14b
        mov r14b, byte[rbx + rax + 1]
        inc rax
        jmp cmm_LBB20_6
cmm_LBB20_15:
        mov byte[rdi + rax + 7], 0
cmm_LBB20_12:
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp wv_navigate_with_mode
cmm_LBB20_8:
        lea rax, [address_limit]
        lea rcx, [message]
        mov qword[rcx], rax
cmm_LBB20_9:
        pop rbx
        pop r14
        pop rbp
        ret
EventFindOpen:
        push rbp
        mov rbp, rsp
        lea rax, [form_focus]
        and qword[rax], 0
        call wv_selection_clear
        lea rax, [focus_link]
        and dword[rax], 0
        lea rax, [editing]
        mov byte[rax], 2
        lea rax, [find_visible]
        mov byte[rax], 1
        lea rax, [page_bottom]
        mov dword[rax], 509
        lea rax, [page_view_h]
        mov dword[rax], 444
        pop rbp
        ret
EventFindClose:
        push rbp
        mov rbp, rsp
        lea rax, [editing]
        mov byte[rax], 0
        lea rax, [ready_text]
        lea rcx, [message]
        mov qword[rcx], rax
        call wv_find_reset
        call wv_find_rebuild
        lea rax, [scroll_y]
        mov edi, dword[rax]
        pop rbp
        jmp wv_set_scroll
EventFindNext:
        lea rax, [find_visible]
        cmp byte[rax], 0
        setne cl
        lea rax, [find_count]
        mov eax, dword[rax]
        test eax, eax
        setne dl
        test cl, dl
        je cmm_LBB23_1
        push rbp
        mov rbp, rsp
        lea rcx, [find_at]
        mov edx, dword[rcx]
        lea esi, [rdx + 1]
        test edx, edx
        cmovne eax, edx
        dec eax
        test edi, edi
        cmove eax, esi
        mov dword[rcx], eax
        call wv_selection_clear
        lea rax, [focus_link]
        and dword[rax], 0
        call wv_find_select
        pop rbp
        jmp wv_find_scroll
cmm_LBB23_1:
        jmp EventFindOpen
EventFindClick:
        push rbp
        mov rbp, rsp
        lea eax, [rsi - 533]
        cmp eax, -20
        jae cmm_LBB24_1
cmm_LBB24_5:
        pop rbp
        ret
cmm_LBB24_1:
        lea eax, [rdi - 6]
        cmp eax, 16
        ja cmm_LBB24_2
        pop rbp
        jmp EventFindClose
cmm_LBB24_2:
        lea eax, [rdi - 82]
        cmp eax, 239
        ja cmm_LBB24_3
        lea rax, [editing]
        mov byte[rax], 2
        pop rbp
        jmp wv_find_position
cmm_LBB24_3:
        lea rax, [find_count]
        cmp dword[rax], 0
        je cmm_LBB24_5
        lea eax, [rdi - 330]
        cmp eax, 20
        setae al
        lea ecx, [rdi - 353]
        cmp ecx, 20
        setae cl
        test al, cl
        jne cmm_LBB24_5
        lea rax, [editing]
        mov byte[rax], 2
        xor eax, eax
        cmp edi, 353
        setb al
        mov edi, eax
        pop rbp
        jmp EventFindNext
EventEscape:
        push rbp
        mov rbp, rsp
        lea rax, [popup]
        lea rcx, [editing]
        mov dl, byte[rcx]
        mov sil, byte[rax]
        or sil, dl
        je cmm_LBB25_3
        cmp dl, 2
        je cmm_LBB25_7
        xor edx, edx
        mov byte[rcx], dl
        mov byte[rax], dl
        pop rbp
        jmp wv_sync_address
cmm_LBB25_3:
        lea rax, [select_begin]
        mov rax, qword[rax]
        lea rcx, [select_end]
        cmp rax, qword[rcx]
        jne cmm_LBB25_8
        lea rax, [find_visible]
        cmp byte[rax], 0
        je cmm_LBB25_5
cmm_LBB25_7:
        pop rbp
        jmp EventFindClose
cmm_LBB25_8:
        pop rbp
        jmp wv_selection_clear
cmm_LBB25_5:
        lea rax, [phase]
        mov eax, dword[rax]
        add eax, -5
        cmp eax, -3
        jae cmm_LBB25_9
        pop rbp
        jmp quit
cmm_LBB25_9:
        pop rbp
        jmp StopLoading
page_scroll:
        push rbp
        mov rbp, rsp
        lea rax, [scroll_y]
        add edi, dword[rax]
        pop rbp
        jmp wv_set_scroll
EventScrollUpAndDown:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call wv_line_height
        mov edi, eax
        neg edi
        cmp ebx, 72
        cmovne edi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp page_scroll
EventClickLink:
        push rbp
        mov rbp, rsp
        test edi, edi
        je cmm_LBB28_3
        test esi, esi
        je cmm_LBB28_4
        xor eax, eax
        cmp esi, 2
        sete al
        mov esi, eax
        pop rbp
        jmp wv_open_alternate
cmm_LBB28_3:
        pop rbp
        ret
cmm_LBB28_4:
        pop rbp
        jmp wv_open_link
LinkTarget:
        push rbp
        mov rbp, rsp
        mov eax, edi
        and eax, 4
        xor ecx, ecx
        or eax, esi
        setne cl
        test dil, 3
        push 2
        pop rax
        cmove eax, ecx
        pop rbp
        ret
FocusNextLink:
        push rbp
        mov rbp, rsp
        lea rax, [link_count]
        mov eax, dword[rax]
        test eax, eax
        je cmm_LBB30_7
        lea rcx, [focus_link]
        mov edx, dword[rcx]
        inc edx
        cmp edx, eax
        push 1
        pop rdi
        cmovbe edi, edx
        mov dword[rcx], edi
        lea rax, [total_glyphs]
        mov ecx, dword[rax]
        lea rax, [records]
        mov rax, qword[rax]
        imul rcx, rcx, 20
        add rcx, 20
        xor edx, edx
cmm_LBB30_2:
        lea rsi, [rdx + 20]
        cmp rcx, rsi
        je cmm_LBB30_6
        mov r8d, edx
        and r8d, -4
        movzx r9d, word[rax + r8 + 18]
        mov rdx, rsi
        cmp edi, r9d
        jne cmm_LBB30_2
        mov edi, dword[rax + r8 + 4]
        jmp cmm_LBB30_5
cmm_LBB30_6:
        call wv_image_link_y
        mov edi, eax
        test eax, eax
        js cmm_LBB30_7
cmm_LBB30_5:
        add edi, -20
        pop rbp
        jmp wv_set_scroll
cmm_LBB30_7:
        pop rbp
        ret
ProcessKeyEvent:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rcx, rdi
        shr rcx, 32
        mov r12, rdi
        shr r12, 48
        mov rax, rdi
        shr rax, 50
        and al, 1
        lea r15, [control_down]
        mov byte[r15], al
        mov rax, rdi
        shr rax, 51
        and al, 1
        lea r9, [alt_down]
        mov byte[r9], al
        mov r13d, r12d
        and r13d, 3
        lea r14, [shift_down]
        mov dword[r14], r13d
        test cl, cl
        js cmm_LBB31_171
        mov rbx, rdi
        movzx r8d, cl
        cmp r8d, 56
        ja cmm_LBB31_3
        mov edx, r8d
        mov rsi, 90076391130791936
        bt rsi, rdx
        jae cmm_LBB31_3
cmm_LBB31_171:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB31_3:
        lea rdx, [drag_kind]
        cmp byte[rdx], 3
        jne cmm_LBB31_5
        mov byte[rdx], 0
cmm_LBB31_5:
        movzx esi, cx
        lea rdx, [key_fallback]
        mov byte[rdx], 0
        lea rdx, [popup]
        movzx edx, byte[rdx]
        cmp edx, 3
        je cmm_LBB31_8
        cmp edx, 4
        jne cmm_LBB31_9
        mov edi, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_selection_menu_key
cmm_LBB31_8:
        mov edi, ebx
        mov dword[rbp - 44], esi
        mov qword[rbp - 56], r8
        call wv_link_menu_key
cmm_LBB31_23:
        lea r9, [alt_down]
        mov r8, qword[rbp - 56]
        lea rax, [key_fallback]
        cmp byte[rax], 0
        je cmm_LBB31_171
cmm_LBB31_24:
        mov edi, dword[r14]
        test edi, edi
        sete al
        cmp r8d, 15
        setne cl
        or cl, al
        jne cmm_LBB31_29
        lea rax, [tab_index]
        mov edi, dword[rax]
        test edi, edi
        jne cmm_LBB31_27
        lea rax, [tab_total]
        mov edi, dword[rax]
cmm_LBB31_27:
        dec edi
cmm_LBB31_28:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_switch_tab
cmm_LBB31_9:
        cmp cx, 306
        je cmm_LBB31_140
        movzx ecx, cx
        cmp ecx, 357
        je cmm_LBB31_119
        cmp ecx, 359
        je cmm_LBB31_149
        cmp ecx, 360
        je cmm_LBB31_16
        cmp ecx, 361
        je cmm_LBB31_139
        cmp ecx, 362
        jne cmm_LBB31_18
cmm_LBB31_15:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_history_back
cmm_LBB31_29:
        cmp r8d, 1
        jne cmm_LBB31_30
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventEscape
cmm_LBB31_30:
        cmp byte[r15], 0
        mov esi, dword[rbp - 44]
        je cmm_LBB31_126
        lea rax, [editing]
        movzx eax, byte[rax]
        cmp eax, 1
        je cmm_LBB31_39
        cmp eax, 2
        jne cmm_LBB31_67
        cmp r8d, 30
        je cmm_LBB31_36
        cmp r8d, 47
        jne cmm_LBB31_37
cmm_LBB31_35:
        mov edi, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_find_edit
cmm_LBB31_16:
        lea rax, [phase]
        mov eax, dword[rax]
        add eax, -5
        cmp eax, -3
        jb cmm_LBB31_171
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp StopLoading
cmm_LBB31_18:
        mov dword[rbp - 44], esi
        test al, al
        jne cmm_LBB31_24
        lea rax, [form_focus]
        cmp qword[rax], 0
        je cmm_LBB31_24
        cmp r8d, 59
        jb cmm_LBB31_22
        cmp r8d, 69
        setb al
        cmp r8d, 87
        sete cl
        or cl, al
        jne cmm_LBB31_24
cmm_LBB31_22:
        mov edi, ebx
        mov esi, dword[rbp - 44]
        mov qword[rbp - 56], r8
        call wv_form_key
        jmp cmm_LBB31_23
cmm_LBB31_39:
        cmp r8d, 12
        je cmm_LBB31_123
        cmp r8d, 13
        je cmm_LBB31_125
        cmp r8d, 15
        je cmm_LBB31_121
        cmp r8d, 17
        je cmm_LBB31_118
        cmp r8d, 18
        je cmm_LBB31_112
        cmp r8d, 19
        je cmm_LBB31_147
        cmp r8d, 20
        je cmm_LBB31_114
        cmp r8d, 22
        je cmm_LBB31_113
        cmp r8d, 24
        je cmm_LBB31_111
        cmp r8d, 28
        je cmm_LBB31_117
        cmp r8d, 78
        je cmm_LBB31_125
        cmp r8d, 33
        je cmm_LBB31_119
        cmp r8d, 35
        je cmm_LBB31_120
        cmp r8d, 36
        je cmm_LBB31_116
        cmp r8d, 38
        je cmm_LBB31_63
        cmp r8d, 45
        je cmm_LBB31_65
        cmp r8d, 46
        je cmm_LBB31_64
        cmp r8d, 47
        je cmm_LBB31_66
        cmp r8d, 49
        je cmm_LBB31_115
        cmp r8d, 63
        je cmm_LBB31_122
        cmp r8d, 74
        je cmm_LBB31_123
        cmp r8d, 75
        je cmm_LBB31_15
        cmp r8d, 77
        je cmm_LBB31_139
        cmp r8d, 30
        jne cmm_LBB31_126
        jmp cmm_LBB31_63
cmm_LBB31_67:
        cmp r8d, 12
        je cmm_LBB31_123
        cmp r8d, 13
        je cmm_LBB31_125
        cmp r8d, 15
        je cmm_LBB31_121
        cmp r8d, 17
        je cmm_LBB31_118
        cmp r8d, 18
        je cmm_LBB31_112
        cmp r8d, 19
        je cmm_LBB31_147
        cmp r8d, 20
        je cmm_LBB31_114
        cmp r8d, 22
        je cmm_LBB31_113
        cmp r8d, 24
        je cmm_LBB31_111
        cmp r8d, 28
        je cmm_LBB31_170
        cmp r8d, 78
        je cmm_LBB31_125
        cmp r8d, 33
        je cmm_LBB31_119
        cmp r8d, 35
        je cmm_LBB31_120
        cmp r8d, 36
        je cmm_LBB31_116
        cmp r8d, 38
        je cmm_LBB31_63
        cmp r8d, 46
        je cmm_LBB31_90
        cmp r8d, 49
        je cmm_LBB31_115
        cmp r8d, 63
        je cmm_LBB31_122
        cmp r8d, 74
        je cmm_LBB31_123
        cmp r8d, 75
        je cmm_LBB31_15
        cmp r8d, 77
        je cmm_LBB31_139
        cmp r8d, 30
        jne cmm_LBB31_126
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_selection_all
cmm_LBB31_36:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_find_all
cmm_LBB31_37:
        lea eax, [r8 - 45]
        cmp eax, 1
        ja cmm_LBB31_91
        mov edi, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_find_publish
cmm_LBB31_91:
        cmp r8d, 12
        je cmm_LBB31_123
        cmp r8d, 13
        je cmm_LBB31_125
        cmp r8d, 15
        je cmm_LBB31_121
        cmp r8d, 17
        je cmm_LBB31_118
        cmp r8d, 18
        je cmm_LBB31_112
        cmp r8d, 19
        je cmm_LBB31_147
        cmp r8d, 20
        je cmm_LBB31_114
        cmp r8d, 22
        je cmm_LBB31_113
        cmp r8d, 78
        je cmm_LBB31_125
        cmp r8d, 28
        je cmm_LBB31_171
        cmp r8d, 33
        je cmm_LBB31_119
        cmp r8d, 35
        je cmm_LBB31_120
        cmp r8d, 36
        je cmm_LBB31_116
        cmp r8d, 38
        je cmm_LBB31_63
        cmp r8d, 49
        je cmm_LBB31_115
        cmp r8d, 63
        je cmm_LBB31_122
        cmp r8d, 74
        je cmm_LBB31_123
        cmp r8d, 75
        je cmm_LBB31_15
        cmp r8d, 77
        je cmm_LBB31_139
        cmp r8d, 24
        jne cmm_LBB31_126
cmm_LBB31_111:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventOpenDialog
cmm_LBB31_119:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventFindOpen
cmm_LBB31_126:
        cmp byte[r9], 0
        je cmm_LBB31_141
        cmp r8d, 60
        je cmm_LBB31_146
        cmp r8d, 61
        je cmm_LBB31_138
        cmp r8d, 63
        je cmm_LBB31_147
        cmp r8d, 64
        je cmm_LBB31_63
        cmp r8d, 71
        je cmm_LBB31_140
        cmp r8d, 87
        je cmm_LBB31_148
        cmp r8d, 77
        je cmm_LBB31_139
        cmp r8d, 75
        je cmm_LBB31_15
        jmp cmm_LBB31_135
cmm_LBB31_139:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_history_forward
cmm_LBB31_140:
        lea rdi, [home_uri]
        xor esi, esi
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_navigate_with_mode
cmm_LBB31_141:
        cmp r8d, 87
        je cmm_LBB31_148
        cmp r8d, 61
        je cmm_LBB31_138
        cmp r8d, 63
        je cmm_LBB31_147
        cmp r8d, 64
        je cmm_LBB31_63
        cmp r8d, 60
        jne cmm_LBB31_135
cmm_LBB31_146:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_edit_source
cmm_LBB31_63:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_address_focus
cmm_LBB31_147:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventRefreshPage
cmm_LBB31_135:
        lea rax, [editing]
        movzx eax, byte[rax]
        cmp eax, 1
        je cmm_LBB31_150
        cmp eax, 2
        jne cmm_LBB31_152
        cmp r8d, 28
        jne cmm_LBB31_35
cmm_LBB31_138:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventFindNext
cmm_LBB31_148:
        lea rax, [images_hidden]
        xor byte[rax], 1
        call wv_cache_clear
cmm_LBB31_149:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp ReloadPage
cmm_LBB31_123:
        push 1
        pop rdi
        jmp cmm_LBB31_124
cmm_LBB31_125:
        xor edi, edi
cmm_LBB31_124:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventSetSmallFont
cmm_LBB31_114:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_new_tab
cmm_LBB31_116:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_open_download_manager
cmm_LBB31_122:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventClearCache
cmm_LBB31_120:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_show_history
cmm_LBB31_113:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_view_source
cmm_LBB31_115:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_new_browser_window
cmm_LBB31_112:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_open_browser_settings
cmm_LBB31_121:
        lea rax, [tab_index]
        mov eax, dword[rax]
        inc eax
        lea rcx, [tab_total]
        xor edi, edi
        cmp eax, dword[rcx]
        cmovb edi, eax
        jmp cmm_LBB31_28
cmm_LBB31_118:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_close_tab
cmm_LBB31_150:
        cmp r8d, 28
        jne cmm_LBB31_151
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventSubmitOmnibox
cmm_LBB31_152:
        cmp r8d, 14
        je cmm_LBB31_15
        cmp r8d, 15
        je cmm_LBB31_168
        cmp r8d, 28
        je cmm_LBB31_169
        cmp r8d, 71
        je cmm_LBB31_165
        cmp r8d, 72
        je cmm_LBB31_161
        cmp r8d, 73
        je cmm_LBB31_164
        mov rax, r8
        cmp eax, 79
        je cmm_LBB31_167
        cmp eax, 81
        je cmm_LBB31_162
        mov r8, rax
        cmp r8d, 80
        jne cmm_LBB31_171
cmm_LBB31_161:
        mov edi, r8d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventScrollUpAndDown
cmm_LBB31_90:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_selection_copy
cmm_LBB31_170:
        test al, al
        jne cmm_LBB31_171
cmm_LBB31_169:
        lea rax, [focus_link]
        mov edi, dword[rax]
        shr r12d, 2
        and r12d, 1
        test r13d, r13d
        push 2
        pop rsi
        cmove esi, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventClickLink
cmm_LBB31_151:
        mov edi, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_box_key
cmm_LBB31_66:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_address_paste
cmm_LBB31_64:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_address_copy
cmm_LBB31_65:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_address_cut
cmm_LBB31_117:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventSearchWeb
cmm_LBB31_165:
        xor edi, edi
        jmp cmm_LBB31_166
cmm_LBB31_162:
        lea rax, [page_view_h]
        mov edi, dword[rax]
        add edi, -38
        jmp cmm_LBB31_163
cmm_LBB31_167:
        lea rax, [page_height]
        mov edi, dword[rax]
cmm_LBB31_166:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_set_scroll
cmm_LBB31_164:
        lea rax, [page_view_h]
        push 38
        pop rdi
        sub edi, dword[rax]
cmm_LBB31_163:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp page_scroll
cmm_LBB31_168:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp FocusNextLink
ProcessMenuClick:
        push rbp
        mov rbp, rsp
        cmp edi, 23
        ja cmm_LBB32_2
        pop rbp
        jmp EventOpenDialog
cmm_LBB32_2:
        cmp edi, 45
        ja cmm_LBB32_4
        lea rdi, [home_uri]
        xor esi, esi
        pop rbp
        jmp wv_navigate_with_mode
cmm_LBB32_4:
        cmp edi, 67
        ja cmm_LBB32_6
        pop rbp
        jmp EventFindOpen
cmm_LBB32_6:
        cmp edi, 89
        ja cmm_LBB32_8
        pop rbp
        jmp wv_new_tab
cmm_LBB32_8:
        cmp edi, 111
        ja cmm_LBB32_10
        pop rbp
        jmp wv_view_source
cmm_LBB32_10:
        cmp edi, 133
        ja cmm_LBB32_12
        pop rbp
        jmp wv_edit_source
cmm_LBB32_12:
        cmp edi, 155
        ja cmm_LBB32_14
        pop rbp
        jmp wv_show_history
cmm_LBB32_14:
        cmp edi, 177
        ja cmm_LBB32_16
        pop rbp
        jmp wv_open_browser_settings
cmm_LBB32_16:
        cmp edi, 199
        ja cmm_LBB32_18
        pop rbp
        jmp EventClearCache
cmm_LBB32_18:
        cmp edi, 221
        ja cmm_LBB32_20
        pop rbp
        jmp wv_open_download_manager
cmm_LBB32_20:
        cmp edi, 243
        ja cmm_LBB32_22
        push 1
        pop rdi
        jmp cmm_LBB32_24
cmm_LBB32_22:
        cmp edi, 265
        ja cmm_LBB32_25
        xor edi, edi
cmm_LBB32_24:
        pop rbp
        jmp EventSetSmallFont
cmm_LBB32_25:
        cmp edi, 293
        ja cmm_LBB32_27
        pop rbp
        jmp wv_open_netsurf
cmm_LBB32_27:
        pop rbp
        ret
EventAllTabsClick:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [tab_width]
        mov ecx, dword[rcx]
        xor edx, edx
        div ecx
        lea rsi, [tab_total]
        mov esi, dword[rsi]
        cmp eax, esi
        jae cmm_LBB33_3
        add ecx, -18
        mov edi, eax
        cmp edx, ecx
        jae cmm_LBB33_2
        pop rbp
        jmp wv_switch_tab
cmm_LBB33_3:
        cmp edx, 19
        ja cmm_LBB33_6
        cmp eax, 4
        ja cmm_LBB33_6
        cmp eax, esi
        jne cmm_LBB33_6
        pop rbp
        jmp wv_new_tab
cmm_LBB33_2:
        pop rbp
        jmp wv_close_tab_at
cmm_LBB33_6:
        pop rbp
        ret
ProcessButtonClick:
        push rbp
        mov rbp, rsp
        lea rax, [form_focus]
        and qword[rax], 0
        lea rax, [popup]
        movzx ecx, byte[rax]
        test ecx, ecx
        je cmm_LBB34_8
        cmp ecx, 2
        je cmm_LBB34_6
        cmp ecx, 3
        je cmm_LBB34_5
        cmp ecx, 4
        jne cmm_LBB34_7
        pop rbp
        jmp wv_selection_menu_click
cmm_LBB34_6:
        pop rbp
        jmp wv_encoding_menu_click
cmm_LBB34_5:
        pop rbp
        jmp wv_link_menu_click
cmm_LBB34_7:
        mov byte[rax], 0
        cmp edi, 567
        jb cmm_LBB34_8
        add esi, -36
        mov edi, esi
        pop rbp
        jmp ProcessMenuClick
cmm_LBB34_8:
        cmp esi, 43
        ja cmm_LBB34_15
        cmp edi, 39
        ja cmm_LBB34_10
        pop rbp
        jmp wv_history_back
cmm_LBB34_15:
        cmp esi, 64
        ja cmm_LBB34_16
        pop rbp
        jmp EventAllTabsClick
cmm_LBB34_10:
        cmp edi, 73
        ja cmm_LBB34_11
        pop rbp
        jmp wv_history_forward
cmm_LBB34_16:
        lea rax, [page_bottom]
        mov eax, dword[rax]
        cmp esi, eax
        jb cmm_LBB34_18
        lea rcx, [find_visible]
        cmp byte[rcx], 0
        je cmm_LBB34_18
        pop rbp
        jmp EventFindClick
cmm_LBB34_18:
        lea rcx, [editing]
        mov byte[rcx], 0
        cmp esi, eax
        jae cmm_LBB34_29
        cmp edi, 732
        jb cmm_LBB34_20
        pop rbp
        jmp wv_scrollbar_start
cmm_LBB34_11:
        cmp edi, 112
        ja cmm_LBB34_12
        pop rbp
        jmp EventRefreshPage
cmm_LBB34_29:
        pop rbp
        jmp wv_open_encoding_menu
cmm_LBB34_12:
        cmp edi, 662
        ja cmm_LBB34_13
        pop rbp
        jmp wv_address_click
cmm_LBB34_20:
        pop rbp
        jmp wv_form_click
cmm_LBB34_13:
        cmp edi, 701
        ja cmm_LBB34_14
        pop rbp
        jmp wv_open_downloads_folder
cmm_LBB34_14:
        mov byte[rax], 1
        pop rbp
        ret
ProcessMouse:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call read_pointer
        mov rdx, rax
        shr rdx, 32
        movzx edi, ax
        mov esi, eax
        shr esi, 16
        lea r8, [hover_point]
        mov ecx, dword[r8]
        mov dword[r8], eax
        test dx, 1792
        je cmm_LBB35_5
        lea r14, [drag_kind]
        mov byte[r14], 0
        bt edx, 8
        jb cmm_LBB35_9
        bt edx, 10
        setae cl
        cmp eax, 4259840
        setb al
        or al, cl
        jne cmm_LBB35_11
        lea rax, [popup]
        mov byte[rax], 0
        lea rax, [page_bottom]
        cmp esi, dword[rax]
        setb al
        cmp edi, 732
        setb cl
        and cl, al
        push 1
        pop rbx
        cmp cl, 1
        jne cmm_LBB35_26
        call wv_link_at
        mov r14d, eax
        call read_click_modifiers
        and eax, 3
        cmp eax, 1
        push 2
        pop rsi
        sbb esi, 0
        mov edi, r14d
        call EventClickLink
        jmp cmm_LBB35_26
cmm_LBB35_5:
        lea r8, [drag_kind]
        movzx r8d, byte[r8]
        test r8d, r8d
        je cmm_LBB35_14
        cmp r8d, 2
        je cmm_LBB35_13
        cmp r8d, 3
        jne cmm_LBB35_17
        mov edi, eax
        mov esi, edx
        pop rbx
        pop r14
        pop rbp
        jmp wv_box_drag
cmm_LBB35_9:
        call ProcessButtonClick
        push 1
        pop rbx
        cmp byte[r14], 1
        jne cmm_LBB35_26
        call read_click_modifiers
        mov ecx, eax
        shr ecx, 2
        and ecx, 1
        test al, 3
        push 2
        pop rax
        cmove eax, ecx
        mov dword[pressed_target], eax
        jmp cmm_LBB35_26
cmm_LBB35_11:
        call wv_auxiliary_click
        jmp cmm_LBB35_12
cmm_LBB35_13:
        mov edi, eax
        mov esi, edx
        pop rbx
        pop r14
        pop rbp
        jmp wv_scrollbar_poll
cmm_LBB35_14:
        lea rdx, [popup]
        cmp byte[rdx], 3
        jne cmm_LBB35_23
        push 2
        pop rbx
        cmp ecx, eax
        je cmm_LBB35_26
        mov edi, eax
        call wv_context_hover
        jmp cmm_LBB35_24
cmm_LBB35_17:
        test dl, 1
        je cmm_LBB35_22
        lea rcx, [drag_x]
        movzx ecx, word[rcx]
        cmp edi, ecx
        jne cmm_LBB35_22
        cmp eax, 4259840
        jb cmm_LBB35_22
        lea rcx, [drag_y]
        cmp esi, dword[rcx]
        jne cmm_LBB35_22
        xor ebx, ebx
        lea rcx, [page_bottom]
        cmp esi, dword[rcx]
        jb cmm_LBB35_26
cmm_LBB35_22:
        mov edi, eax
        mov esi, edx
        call wv_selection_poll
        mov esi, dword[pressed_target]
        mov edi, eax
        call EventClickLink
cmm_LBB35_12:
        push 1
        pop rbx
cmm_LBB35_26:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB35_23:
        call wv_refresh_hover
        push 2
        pop rbx
cmm_LBB35_24:
        test eax, eax
        je cmm_LBB35_26
        call wv_paint
        jmp cmm_LBB35_26
WaitBrowserEvent:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [drag_kind]
        cmp byte[rbx], 0
        mov edi, 100696079
        push 2
        pop rsi
        jne cmm_LBB36_3
        lea rax, [dialog_pid]
        cmp qword[rax], 0
        jne cmm_LBB36_3
        lea rax, [phase]
        mov eax, dword[rax]
        add eax, -5
        xor ecx, ecx
        cmp eax, -3
        setb cl
        mov rsi, rcx
        neg rsi
        or rsi, 2
        lea rax, [asset_mode]
        cmp byte[rax], 0
        setne al
        or cl, al
        lea rax, [launch_queue]
        cmp qword[rax], 0
        setne al
        and al, cl
        movzx edi, al
        shl edi, 16
        or edi, 100696079
cmm_LBB36_3:
        call wait_browser
        test rax, rax
        js cmm_LBB36_12
        bt eax, 25
        jb cmm_LBB36_14
        bt eax, 16
        jb cmm_LBB36_16
        test al, 1
        jne cmm_LBB36_18
        test ax, ax
        js cmm_LBB36_19
        test al, 8
        jne cmm_LBB36_22
        test eax, 67108870
        jne cmm_LBB36_11
        cmp byte[rbx], 0
        je cmm_LBB36_13
cmm_LBB36_11:
        add rsp, 8
        pop rbx
        pop rbp
        jmp ProcessMouse
cmm_LBB36_12:
        lea rax, [launch_queue]
        and qword[rax], 0
cmm_LBB36_13:
        push 2
        jmp cmm_LBB36_27
cmm_LBB36_14:
        lea rax, [hover_point]
        or dword[rax], -1
        mov byte[rbx], 0
        lea rax, [popup]
        cmp byte[rax], 0
        je cmm_LBB36_17
        mov byte[rax], 0
        jmp cmm_LBB36_26
cmm_LBB36_16:
        call wv_receive_launch
        jmp cmm_LBB36_26
cmm_LBB36_17:
        call wv_clear_hover
        mov ecx, eax
        xor eax, eax
        cmp ecx, 1
        adc eax, 1
        jmp cmm_LBB36_28
cmm_LBB36_18:
        lea rax, [hover_point]
        or dword[rax], -1
        call read_browser_key
        mov rdi, rax
        call ProcessKeyEvent
cmm_LBB36_26:
        push 1
cmm_LBB36_27:
        pop rax
cmm_LBB36_28:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB36_19:
        call read_side
        cmp eax, 16
        je cmm_LBB36_25
        cmp eax, 8
        jne cmm_LBB36_24
        call wv_history_back
        jmp cmm_LBB36_26
cmm_LBB36_22:
        call read_wheel
        mov rcx, rax
        shr rcx, 48
        add ecx, -65
        lea rdx, [page_view_h]
        cmp ecx, dword[rdx]
        jae cmm_LBB36_24
        lea rcx, [popup]
        mov byte[rcx], 0
        imul edi, eax, 48
        call page_scroll
        jmp cmm_LBB36_26
cmm_LBB36_24:
        xor eax, eax
        jmp cmm_LBB36_28
cmm_LBB36_25:
        call wv_history_forward
        jmp cmm_LBB36_26
draw_window:
        push rbp
        mov rbp, rsp
        lea rax, [drag_kind]
        cmp byte[rax], 0
        jne cmm_LBB37_2
        call wv_pump_images
cmm_LBB37_2:
        call wv_refresh_hover
        pop rbp
        jmp wv_paint
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        lea rax, [hover_point]
        or dword[rax], -1
        call wv_load_settings
        mov rdi, rbx
        call HandleParam
        mov ebx, eax
        call wv_initialize_view
        lea rax, [tab_store]
        mov rdi, qword[rax]
        lea rax, [active_tab]
        mov qword[rax], rdi
        lea rax, [tab_total]
        mov dword[rax], 1
        call wv_history_prepare
        test eax, eax
        je cmm_LBB38_15
        push 4
        pop rdi
        call wv_disk_cache
        test ebx, ebx
        je cmm_LBB38_3
        lea rdi, [home_uri]
        xor esi, esi
        call wv_navigate_with_mode
        lea rax, [address_limit]
        lea rcx, [message]
        mov qword[rcx], rax
        jmp cmm_LBB38_4
cmm_LBB38_15:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB38_3:
        lea rax, [source_mode]
        movzx esi, byte[rax]
        lea rdi, [address]
        call wv_navigate_with_mode
cmm_LBB38_4:
        lea r14, [dialog_pid]
        lea r15, [phase]
        lea r12, [asset_mode]
        lea rbx, [dialog_path]
cmm_LBB38_5:
        call draw_window
cmm_LBB38_6:
        cmp qword[r14], 0
        je cmm_LBB38_9
        call wv_poll_file_dialog
        test eax, eax
        jne cmm_LBB38_8
cmm_LBB38_9:
        call WaitBrowserEvent
        cmp eax, 2
        je cmm_LBB38_11
        cmp eax, 1
        je cmm_LBB38_5
        jmp cmm_LBB38_6
cmm_LBB38_11:
        mov eax, dword[r15]
        add eax, -5
        cmp eax, -3
        jb cmm_LBB38_6
        call wv_advance_download
        cmp dword[r15], 5
        mov al, byte[r12]
        jne cmm_LBB38_5
        test al, al
        jne cmm_LBB38_5
        call wv_display_document
        jmp cmm_LBB38_5
cmm_LBB38_8:
        mov rdi, rbx
        xor esi, esi
        call wv_navigate_with_mode
        jmp cmm_LBB38_5
cmm_L_str:
        db 115,101,99,117,114,101,0
cmm_L_str_1:
        db 109,97,120,45,97,103,101,0
cmm_L_str_2:
        db 13,10,67,111,111,107,105,101,58,32,0
cmm_L_str_3:
        db 59,32,0
cmm_L_str_4:
        db 33,35,36,37,38,39,42,43,45,46,94,95,96,124,126,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
pressed_target:
        dd 0
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
