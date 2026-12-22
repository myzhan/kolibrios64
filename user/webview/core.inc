; Generated native x86-64 assembly.
HandleParam:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        cmp eax, 1970238253
        je cmm_LBB0_5
        cmp eax, 2003136045
        jne cmm_LBB0_7
        cmp byte[rdi + 4], 32
        jne cmm_LBB0_7
        add rdi, 5
        jmp cmm_LBB0_4
cmm_LBB0_5:
        cmp dword[rdi + 4], 543515506
        jne cmm_LBB0_7
        add rdi, 8
        lea rax, [source_mode]
        mov byte[rax], 1
cmm_LBB0_4:
        push 1
        pop rsi
        jmp cmm_LBB0_8
cmm_LBB0_7:
        cmp al, 1
        push 2
        pop rsi
        sbb esi, 0
cmm_LBB0_8:
        cmp byte[rdi], 0
        jne cmm_LBB0_10
        lea rdi, [home_uri]
cmm_LBB0_10:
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
        jae cmm_LBB4_1
        pop rbp
        jmp ReloadPage
cmm_LBB4_1:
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
        je cmm_LBB6_10
        mov byte[rax], dil
        call wv_persist_page_font
        lea rax, [document_ready]
        cmp byte[rax], 0
        je cmm_LBB6_10
        lea r15, [total_glyphs]
        mov ebx, dword[r15]
        lea r14, [records]
        mov rax, qword[r14]
        lea r12, [scroll_y]
        mov ecx, dword[r12]
        imul rdx, rbx, 20
        xor esi, esi
        xor edi, edi
cmm_LBB6_3:
        cmp rdx, rsi
        je cmm_LBB6_6
        mov r8d, esi
        and r8d, -4
        cmp dword[rax + r8 + 4], ecx
        jae cmm_LBB6_5
        inc edi
        add rsi, 20
        jmp cmm_LBB6_3
cmm_LBB6_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB6_5:
        mov ebx, edi
cmm_LBB6_6:
        call wv_layout_document
        mov edi, dword[r12]
        test edi, edi
        je cmm_LBB6_9
        cmp ebx, dword[r15]
        jae cmm_LBB6_9
        mov rax, qword[r14]
        imul ecx, ebx, 20
        mov edi, dword[rcx + rax + 4]
cmm_LBB6_9:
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
        je cmm_LBB8_7
        lea rax, [search_engine]
        mov cl, byte[rax]
        test cl, cl
        je cmm_LBB8_5
        xor edi, edi
        lea rdx, [next_url]
cmm_LBB8_3:
        test cl, cl
        je cmm_LBB8_8
        mov esi, edi
        mov byte[rdx + rsi], cl
        inc edi
        mov cl, byte[rax + rdi]
        jmp cmm_LBB8_3
cmm_LBB8_8:
        call wv_encode_search
        test eax, eax
        je cmm_LBB8_9
        lea rdi, [next_url]
        xor esi, esi
        pop rbp
        jmp wv_navigate_with_mode
cmm_LBB8_5:
        lea rax, [search_disabled]
        jmp cmm_LBB8_6
cmm_LBB8_9:
        lea rax, [address_limit]
cmm_LBB8_6:
        lea rcx, [message]
        mov qword[rcx], rax
cmm_LBB8_7:
        pop rbp
        ret
IsAddress:
        lea rcx, [address]
        mov al, byte[rcx]
        cmp al, 47
        jne cmm_LBB9_2
        push 2
        pop rax
        ret
cmm_LBB9_2:
        xor edx, edx
        push 1
        pop rsi
        mov edi, esi
cmm_LBB9_3:
        test al, al
        je cmm_LBB9_8
        movzx r9d, al
        cmp r9d, 32
        je cmm_LBB9_12
        mov r8d, edi
        cmp r9d, 58
        je cmm_LBB9_6
        and al, -2
        cmp al, 46
        cmove edx, esi
        mov al, byte[rcx + r8]
        inc edi
        jmp cmm_LBB9_3
cmm_LBB9_8:
        push 1
        pop rax
        test edx, edx
        je cmm_LBB9_9
cmm_LBB9_13:
        ret
cmm_LBB9_6:
        mov al, byte[rcx + r8]
        add al, -48
        cmp al, 10
        push 2
        pop rax
        sbb eax, 0
        ret
cmm_LBB9_9:
        push rbp
        mov rbp, rsp
        xor edx, edx
        lea rsi, [local_host]
        pop rbp
cmm_LBB9_10:
        cmp rdx, 10
        je cmm_LBB9_13
        mov dil, byte[rcx + rdx]
        cmp dil, byte[rsi + rdx]
        lea rdx, [rdx + 1]
        je cmm_LBB9_10
cmm_LBB9_12:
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
        je cmm_LBB10_9
        call IsAddress
        test eax, eax
        je cmm_LBB10_10
        cmp eax, 2
        jne cmm_LBB10_3
        lea rdi, [address]
        jmp cmm_LBB10_12
cmm_LBB10_10:
        pop rbx
        pop r14
        pop rbp
        jmp EventSearchWeb
cmm_LBB10_3:
        xor eax, eax
        lea rcx, [http_prefix]
        lea rdi, [next_url]
cmm_LBB10_4:
        cmp rax, 7
        je cmm_LBB10_5
        mov dl, byte[rcx + rax]
        mov byte[rdi + rax], dl
        inc rax
        jmp cmm_LBB10_4
cmm_LBB10_5:
        xor eax, eax
cmm_LBB10_6:
        test r14b, r14b
        je cmm_LBB10_15
        cmp eax, 4088
        je cmm_LBB10_8
        mov byte[rdi + rax + 7], r14b
        mov r14b, byte[rbx + rax + 1]
        inc rax
        jmp cmm_LBB10_6
cmm_LBB10_15:
        mov byte[rdi + rax + 7], 0
cmm_LBB10_12:
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp wv_navigate_with_mode
cmm_LBB10_8:
        lea rax, [address_limit]
        lea rcx, [message]
        mov qword[rcx], rax
cmm_LBB10_9:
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
        je cmm_LBB13_1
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
cmm_LBB13_1:
        jmp EventFindOpen
EventFindClick:
        push rbp
        mov rbp, rsp
        lea eax, [rsi - 533]
        cmp eax, -20
        jae cmm_LBB14_1
cmm_LBB14_5:
        pop rbp
        ret
cmm_LBB14_1:
        lea eax, [rdi - 6]
        cmp eax, 16
        ja cmm_LBB14_2
        pop rbp
        jmp EventFindClose
cmm_LBB14_2:
        lea eax, [rdi - 82]
        cmp eax, 239
        ja cmm_LBB14_3
        lea rax, [editing]
        mov byte[rax], 2
        pop rbp
        jmp wv_find_position
cmm_LBB14_3:
        lea rax, [find_count]
        cmp dword[rax], 0
        je cmm_LBB14_5
        lea eax, [rdi - 330]
        cmp eax, 20
        setae al
        lea ecx, [rdi - 353]
        cmp ecx, 20
        setae cl
        test al, cl
        jne cmm_LBB14_5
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
        je cmm_LBB15_3
        cmp dl, 2
        je cmm_LBB15_7
        xor edx, edx
        mov byte[rcx], dl
        mov byte[rax], dl
        pop rbp
        jmp wv_sync_address
cmm_LBB15_3:
        lea rax, [select_begin]
        mov rax, qword[rax]
        lea rcx, [select_end]
        cmp rax, qword[rcx]
        jne cmm_LBB15_8
        lea rax, [find_visible]
        cmp byte[rax], 0
        je cmm_LBB15_5
cmm_LBB15_7:
        pop rbp
        jmp EventFindClose
cmm_LBB15_8:
        pop rbp
        jmp wv_selection_clear
cmm_LBB15_5:
        lea rax, [phase]
        mov eax, dword[rax]
        add eax, -5
        cmp eax, -3
        jae cmm_LBB15_9
        pop rbp
        jmp quit
cmm_LBB15_9:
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
FocusNextLink:
        push rbp
        mov rbp, rsp
        lea rax, [link_count]
        mov eax, dword[rax]
        test eax, eax
        je cmm_LBB18_5
        lea rcx, [focus_link]
        mov edx, dword[rcx]
        inc edx
        cmp edx, eax
        push 1
        pop rax
        cmovbe eax, edx
        mov dword[rcx], eax
        lea rcx, [total_glyphs]
        mov edx, dword[rcx]
        lea rcx, [records]
        mov rcx, qword[rcx]
        imul rdx, rdx, 20
        add rdx, 20
        xor esi, esi
cmm_LBB18_2:
        lea rdi, [rsi + 20]
        cmp rdx, rdi
        je cmm_LBB18_5
        mov r8d, esi
        and r8d, -4
        movzx r9d, word[rcx + r8 + 18]
        mov rsi, rdi
        cmp eax, r9d
        jne cmm_LBB18_2
        mov edi, dword[rcx + r8 + 4]
        add edi, -20
        pop rbp
        jmp wv_set_scroll
cmm_LBB18_5:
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
        push rax
        mov rcx, rdi
        shr rcx, 32
        mov rdx, rdi
        shr rdx, 48
        mov rax, rdi
        shr rax, 50
        and al, 1
        lea r13, [control_down]
        mov byte[r13], al
        mov rax, rdi
        shr rax, 51
        and al, 1
        lea r12, [alt_down]
        mov byte[r12], al
        and edx, 3
        lea r15, [shift_down]
        mov dword[r15], edx
        test cl, cl
        js cmm_LBB19_170
        mov rbx, rdi
        movzx r14d, cl
        cmp r14d, 56
        ja cmm_LBB19_3
        mov edx, r14d
        mov rsi, 90076391130791936
        bt rsi, rdx
        jae cmm_LBB19_3
cmm_LBB19_170:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB19_3:
        lea rdx, [drag_kind]
        cmp byte[rdx], 3
        jne cmm_LBB19_5
        mov byte[rdx], 0
cmm_LBB19_5:
        movzx esi, cx
        lea rdx, [key_fallback]
        mov byte[rdx], 0
        lea rdx, [popup]
        movzx edx, byte[rdx]
        cmp edx, 3
        je cmm_LBB19_8
        cmp edx, 4
        jne cmm_LBB19_9
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_selection_menu_key
cmm_LBB19_8:
        mov edi, ebx
        mov dword[rbp - 44], esi
        call wv_link_menu_key
cmm_LBB19_23:
        lea rax, [key_fallback]
        cmp byte[rax], 0
        je cmm_LBB19_170
cmm_LBB19_24:
        mov edi, dword[r15]
        test edi, edi
        sete al
        cmp r14d, 15
        setne cl
        or cl, al
        jne cmm_LBB19_29
        lea rax, [tab_index]
        mov edi, dword[rax]
        test edi, edi
        jne cmm_LBB19_27
        lea rax, [tab_total]
        mov edi, dword[rax]
cmm_LBB19_27:
        dec edi
cmm_LBB19_28:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_switch_tab
cmm_LBB19_9:
        cmp cx, 306
        je cmm_LBB19_140
        movzx ecx, cx
        cmp ecx, 357
        je cmm_LBB19_119
        cmp ecx, 359
        je cmm_LBB19_149
        cmp ecx, 360
        je cmm_LBB19_16
        cmp ecx, 361
        je cmm_LBB19_139
        cmp ecx, 362
        jne cmm_LBB19_18
cmm_LBB19_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_history_back
cmm_LBB19_29:
        cmp r14d, 1
        jne cmm_LBB19_30
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventEscape
cmm_LBB19_30:
        cmp byte[r13], 0
        mov esi, dword[rbp - 44]
        je cmm_LBB19_126
        lea rax, [editing]
        movzx eax, byte[rax]
        cmp eax, 1
        je cmm_LBB19_39
        cmp eax, 2
        jne cmm_LBB19_67
        cmp r14d, 30
        je cmm_LBB19_36
        cmp r14d, 47
        jne cmm_LBB19_37
cmm_LBB19_35:
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_find_edit
cmm_LBB19_16:
        lea rax, [phase]
        mov eax, dword[rax]
        add eax, -5
        cmp eax, -3
        jb cmm_LBB19_170
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp StopLoading
cmm_LBB19_18:
        mov dword[rbp - 44], esi
        test al, al
        jne cmm_LBB19_24
        lea rax, [form_focus]
        cmp qword[rax], 0
        je cmm_LBB19_24
        cmp r14d, 59
        jb cmm_LBB19_22
        cmp r14d, 69
        setb al
        cmp r14d, 87
        sete cl
        or cl, al
        jne cmm_LBB19_24
cmm_LBB19_22:
        mov edi, ebx
        mov esi, dword[rbp - 44]
        call wv_form_key
        jmp cmm_LBB19_23
cmm_LBB19_39:
        cmp r14d, 12
        je cmm_LBB19_123
        cmp r14d, 13
        je cmm_LBB19_125
        cmp r14d, 15
        je cmm_LBB19_121
        cmp r14d, 17
        je cmm_LBB19_118
        cmp r14d, 18
        je cmm_LBB19_112
        cmp r14d, 19
        je cmm_LBB19_147
        cmp r14d, 20
        je cmm_LBB19_114
        cmp r14d, 22
        je cmm_LBB19_113
        cmp r14d, 24
        je cmm_LBB19_111
        cmp r14d, 28
        je cmm_LBB19_117
        cmp r14d, 78
        je cmm_LBB19_125
        cmp r14d, 33
        je cmm_LBB19_119
        cmp r14d, 35
        je cmm_LBB19_120
        cmp r14d, 36
        je cmm_LBB19_116
        cmp r14d, 38
        je cmm_LBB19_63
        cmp r14d, 45
        je cmm_LBB19_65
        cmp r14d, 46
        je cmm_LBB19_64
        cmp r14d, 47
        je cmm_LBB19_66
        cmp r14d, 49
        je cmm_LBB19_115
        cmp r14d, 63
        je cmm_LBB19_122
        cmp r14d, 74
        je cmm_LBB19_123
        cmp r14d, 75
        je cmm_LBB19_15
        cmp r14d, 77
        je cmm_LBB19_139
        cmp r14d, 30
        jne cmm_LBB19_126
        jmp cmm_LBB19_63
cmm_LBB19_67:
        cmp r14d, 12
        je cmm_LBB19_123
        cmp r14d, 13
        je cmm_LBB19_125
        cmp r14d, 15
        je cmm_LBB19_121
        cmp r14d, 17
        je cmm_LBB19_118
        cmp r14d, 18
        je cmm_LBB19_112
        cmp r14d, 19
        je cmm_LBB19_147
        cmp r14d, 20
        je cmm_LBB19_114
        cmp r14d, 22
        je cmm_LBB19_113
        cmp r14d, 24
        je cmm_LBB19_111
        cmp r14d, 28
        je cmm_LBB19_170
        cmp r14d, 78
        je cmm_LBB19_125
        cmp r14d, 33
        je cmm_LBB19_119
        cmp r14d, 35
        je cmm_LBB19_120
        cmp r14d, 36
        je cmm_LBB19_116
        cmp r14d, 38
        je cmm_LBB19_63
        cmp r14d, 46
        je cmm_LBB19_90
        cmp r14d, 49
        je cmm_LBB19_115
        cmp r14d, 63
        je cmm_LBB19_122
        cmp r14d, 74
        je cmm_LBB19_123
        cmp r14d, 75
        je cmm_LBB19_15
        cmp r14d, 77
        je cmm_LBB19_139
        cmp r14d, 30
        jne cmm_LBB19_126
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_selection_all
cmm_LBB19_36:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_find_all
cmm_LBB19_37:
        lea eax, [r14 - 45]
        cmp eax, 1
        ja cmm_LBB19_91
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_find_publish
cmm_LBB19_91:
        cmp r14d, 12
        je cmm_LBB19_123
        cmp r14d, 13
        je cmm_LBB19_125
        cmp r14d, 15
        je cmm_LBB19_121
        cmp r14d, 17
        je cmm_LBB19_118
        cmp r14d, 18
        je cmm_LBB19_112
        cmp r14d, 19
        je cmm_LBB19_147
        cmp r14d, 20
        je cmm_LBB19_114
        cmp r14d, 22
        je cmm_LBB19_113
        cmp r14d, 78
        je cmm_LBB19_125
        cmp r14d, 28
        je cmm_LBB19_170
        cmp r14d, 33
        je cmm_LBB19_119
        cmp r14d, 35
        je cmm_LBB19_120
        cmp r14d, 36
        je cmm_LBB19_116
        cmp r14d, 38
        je cmm_LBB19_63
        cmp r14d, 49
        je cmm_LBB19_115
        cmp r14d, 63
        je cmm_LBB19_122
        cmp r14d, 74
        je cmm_LBB19_123
        cmp r14d, 75
        je cmm_LBB19_15
        cmp r14d, 77
        je cmm_LBB19_139
        cmp r14d, 24
        jne cmm_LBB19_126
cmm_LBB19_111:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventOpenDialog
cmm_LBB19_119:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventFindOpen
cmm_LBB19_126:
        cmp byte[r12], 0
        je cmm_LBB19_141
        cmp r14d, 60
        je cmm_LBB19_146
        cmp r14d, 61
        je cmm_LBB19_138
        cmp r14d, 63
        je cmm_LBB19_147
        cmp r14d, 64
        je cmm_LBB19_63
        cmp r14d, 71
        je cmm_LBB19_140
        cmp r14d, 87
        je cmm_LBB19_148
        cmp r14d, 77
        je cmm_LBB19_139
        cmp r14d, 75
        je cmm_LBB19_15
        jmp cmm_LBB19_135
cmm_LBB19_139:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_history_forward
cmm_LBB19_140:
        lea rdi, [home_uri]
        xor esi, esi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_navigate_with_mode
cmm_LBB19_141:
        cmp r14d, 87
        je cmm_LBB19_148
        cmp r14d, 61
        je cmm_LBB19_138
        cmp r14d, 63
        je cmm_LBB19_147
        cmp r14d, 64
        je cmm_LBB19_63
        cmp r14d, 60
        jne cmm_LBB19_135
cmm_LBB19_146:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_edit_source
cmm_LBB19_63:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_address_focus
cmm_LBB19_147:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventRefreshPage
cmm_LBB19_135:
        lea rax, [editing]
        movzx eax, byte[rax]
        cmp eax, 1
        je cmm_LBB19_150
        cmp eax, 2
        jne cmm_LBB19_152
        cmp r14d, 28
        jne cmm_LBB19_35
cmm_LBB19_138:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventFindNext
cmm_LBB19_148:
        lea rax, [images_hidden]
        xor byte[rax], 1
        call wv_cache_clear
cmm_LBB19_149:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp ReloadPage
cmm_LBB19_123:
        push 1
        pop rdi
        jmp cmm_LBB19_124
cmm_LBB19_125:
        xor edi, edi
cmm_LBB19_124:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventSetSmallFont
cmm_LBB19_114:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_new_tab
cmm_LBB19_116:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_open_download_manager
cmm_LBB19_122:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventClearCache
cmm_LBB19_120:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_show_history
cmm_LBB19_113:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_view_source
cmm_LBB19_115:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_new_browser_window
cmm_LBB19_112:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_open_browser_settings
cmm_LBB19_121:
        lea rax, [tab_index]
        mov eax, dword[rax]
        inc eax
        lea rcx, [tab_total]
        xor edi, edi
        cmp eax, dword[rcx]
        cmovb edi, eax
        jmp cmm_LBB19_28
cmm_LBB19_118:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_close_tab
cmm_LBB19_150:
        cmp r14d, 28
        jne cmm_LBB19_151
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventSubmitOmnibox
cmm_LBB19_152:
        cmp r14d, 14
        je cmm_LBB19_15
        cmp r14d, 15
        je cmm_LBB19_168
        cmp r14d, 28
        je cmm_LBB19_169
        cmp r14d, 71
        je cmm_LBB19_165
        cmp r14d, 72
        je cmm_LBB19_161
        cmp r14d, 73
        je cmm_LBB19_164
        cmp r14d, 79
        je cmm_LBB19_167
        cmp r14d, 81
        je cmm_LBB19_162
        cmp r14d, 80
        jne cmm_LBB19_170
cmm_LBB19_161:
        mov edi, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventScrollUpAndDown
cmm_LBB19_90:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_selection_copy
cmm_LBB19_151:
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_box_key
cmm_LBB19_66:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_address_paste
cmm_LBB19_64:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_address_copy
cmm_LBB19_65:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_address_cut
cmm_LBB19_117:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp EventSearchWeb
cmm_LBB19_165:
        xor edi, edi
        jmp cmm_LBB19_166
cmm_LBB19_162:
        lea rax, [page_view_h]
        mov edi, dword[rax]
        add edi, -38
        jmp cmm_LBB19_163
cmm_LBB19_167:
        lea rax, [page_height]
        mov edi, dword[rax]
cmm_LBB19_166:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_set_scroll
cmm_LBB19_164:
        lea rax, [page_view_h]
        push 38
        pop rdi
        sub edi, dword[rax]
cmm_LBB19_163:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp page_scroll
cmm_LBB19_169:
        lea rax, [focus_link]
        mov edi, dword[rax]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wv_open_link
cmm_LBB19_168:
        add rsp, 8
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
        ja cmm_LBB20_2
        pop rbp
        jmp EventOpenDialog
cmm_LBB20_2:
        cmp edi, 45
        ja cmm_LBB20_4
        lea rdi, [home_uri]
        xor esi, esi
        pop rbp
        jmp wv_navigate_with_mode
cmm_LBB20_4:
        cmp edi, 67
        ja cmm_LBB20_6
        pop rbp
        jmp EventFindOpen
cmm_LBB20_6:
        cmp edi, 89
        ja cmm_LBB20_8
        pop rbp
        jmp wv_new_tab
cmm_LBB20_8:
        cmp edi, 111
        ja cmm_LBB20_10
        pop rbp
        jmp wv_view_source
cmm_LBB20_10:
        cmp edi, 133
        ja cmm_LBB20_12
        pop rbp
        jmp wv_edit_source
cmm_LBB20_12:
        cmp edi, 155
        ja cmm_LBB20_14
        pop rbp
        jmp wv_show_history
cmm_LBB20_14:
        cmp edi, 177
        ja cmm_LBB20_16
        pop rbp
        jmp wv_open_browser_settings
cmm_LBB20_16:
        cmp edi, 199
        ja cmm_LBB20_18
        pop rbp
        jmp EventClearCache
cmm_LBB20_18:
        cmp edi, 221
        ja cmm_LBB20_20
        pop rbp
        jmp wv_open_download_manager
cmm_LBB20_20:
        cmp edi, 243
        ja cmm_LBB20_22
        push 1
        pop rdi
        jmp cmm_LBB20_24
cmm_LBB20_22:
        cmp edi, 265
        ja cmm_LBB20_25
        xor edi, edi
cmm_LBB20_24:
        pop rbp
        jmp EventSetSmallFont
cmm_LBB20_25:
        cmp edi, 293
        ja cmm_LBB20_27
        pop rbp
        jmp wv_open_netsurf
cmm_LBB20_27:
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
        jae cmm_LBB21_3
        add ecx, -18
        mov edi, eax
        cmp edx, ecx
        jae cmm_LBB21_2
        pop rbp
        jmp wv_switch_tab
cmm_LBB21_3:
        cmp edx, 19
        ja cmm_LBB21_6
        cmp eax, 4
        ja cmm_LBB21_6
        cmp eax, esi
        jne cmm_LBB21_6
        pop rbp
        jmp wv_new_tab
cmm_LBB21_2:
        pop rbp
        jmp wv_close_tab_at
cmm_LBB21_6:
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
        je cmm_LBB22_8
        cmp ecx, 2
        je cmm_LBB22_6
        cmp ecx, 3
        je cmm_LBB22_5
        cmp ecx, 4
        jne cmm_LBB22_7
        pop rbp
        jmp wv_selection_menu_click
cmm_LBB22_6:
        pop rbp
        jmp wv_encoding_menu_click
cmm_LBB22_5:
        pop rbp
        jmp wv_link_menu_click
cmm_LBB22_7:
        mov byte[rax], 0
        cmp edi, 567
        jb cmm_LBB22_8
        add esi, -36
        mov edi, esi
        pop rbp
        jmp ProcessMenuClick
cmm_LBB22_8:
        cmp esi, 43
        ja cmm_LBB22_15
        cmp edi, 39
        ja cmm_LBB22_10
        pop rbp
        jmp wv_history_back
cmm_LBB22_15:
        cmp esi, 64
        ja cmm_LBB22_16
        pop rbp
        jmp EventAllTabsClick
cmm_LBB22_10:
        cmp edi, 73
        ja cmm_LBB22_11
        pop rbp
        jmp wv_history_forward
cmm_LBB22_16:
        lea rax, [page_bottom]
        mov eax, dword[rax]
        cmp esi, eax
        jb cmm_LBB22_18
        lea rcx, [find_visible]
        cmp byte[rcx], 0
        je cmm_LBB22_18
        pop rbp
        jmp EventFindClick
cmm_LBB22_18:
        lea rcx, [editing]
        mov byte[rcx], 0
        cmp esi, eax
        jae cmm_LBB22_29
        cmp edi, 732
        jb cmm_LBB22_20
        pop rbp
        jmp wv_scrollbar_start
cmm_LBB22_11:
        cmp edi, 112
        ja cmm_LBB22_12
        pop rbp
        jmp EventRefreshPage
cmm_LBB22_29:
        pop rbp
        jmp wv_open_encoding_menu
cmm_LBB22_12:
        cmp edi, 662
        ja cmm_LBB22_13
        pop rbp
        jmp wv_address_click
cmm_LBB22_20:
        pop rbp
        jmp wv_form_click
cmm_LBB22_13:
        cmp edi, 701
        ja cmm_LBB22_14
        pop rbp
        jmp wv_open_downloads_folder
cmm_LBB22_14:
        mov byte[rax], 1
        pop rbp
        ret
ProcessMouse:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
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
        je cmm_LBB23_3
        lea rax, [drag_kind]
        mov byte[rax], 0
        bt edx, 8
        jb cmm_LBB23_7
        call wv_auxiliary_click
        jmp cmm_LBB23_8
cmm_LBB23_3:
        lea r8, [drag_kind]
        movzx r8d, byte[r8]
        test r8d, r8d
        je cmm_LBB23_10
        cmp r8d, 2
        je cmm_LBB23_9
        cmp r8d, 3
        jne cmm_LBB23_13
        mov edi, eax
        mov esi, edx
        add rsp, 8
        pop rbx
        pop rbp
        jmp wv_box_drag
cmm_LBB23_7:
        call ProcessButtonClick
        jmp cmm_LBB23_8
cmm_LBB23_9:
        mov edi, eax
        mov esi, edx
        add rsp, 8
        pop rbx
        pop rbp
        jmp wv_scrollbar_poll
cmm_LBB23_10:
        lea rdx, [popup]
        cmp byte[rdx], 3
        jne cmm_LBB23_19
        push 2
        pop rbx
        cmp ecx, eax
        je cmm_LBB23_22
        mov edi, eax
        call wv_context_hover
        jmp cmm_LBB23_20
cmm_LBB23_13:
        test dl, 1
        je cmm_LBB23_18
        lea rcx, [drag_x]
        movzx ecx, word[rcx]
        cmp edi, ecx
        jne cmm_LBB23_18
        cmp eax, 4259840
        jb cmm_LBB23_18
        lea rcx, [drag_y]
        cmp esi, dword[rcx]
        jne cmm_LBB23_18
        xor ebx, ebx
        lea rcx, [page_bottom]
        cmp esi, dword[rcx]
        jb cmm_LBB23_22
cmm_LBB23_18:
        mov edi, eax
        mov esi, edx
        call wv_selection_poll
cmm_LBB23_8:
        push 1
        pop rbx
cmm_LBB23_22:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB23_19:
        call wv_refresh_hover
        push 2
        pop rbx
cmm_LBB23_20:
        test eax, eax
        je cmm_LBB23_22
        call wv_paint
        jmp cmm_LBB23_22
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
        jne cmm_LBB24_3
        lea rax, [dialog_pid]
        cmp qword[rax], 0
        jne cmm_LBB24_3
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
cmm_LBB24_3:
        call wait_browser
        test rax, rax
        js cmm_LBB24_12
        bt eax, 25
        jb cmm_LBB24_14
        bt eax, 16
        jb cmm_LBB24_16
        test al, 1
        jne cmm_LBB24_18
        test ax, ax
        js cmm_LBB24_19
        test al, 8
        jne cmm_LBB24_22
        test eax, 67108870
        jne cmm_LBB24_11
        cmp byte[rbx], 0
        je cmm_LBB24_13
cmm_LBB24_11:
        add rsp, 8
        pop rbx
        pop rbp
        jmp ProcessMouse
cmm_LBB24_12:
        lea rax, [launch_queue]
        and qword[rax], 0
cmm_LBB24_13:
        push 2
        jmp cmm_LBB24_27
cmm_LBB24_14:
        lea rax, [hover_point]
        or dword[rax], -1
        mov byte[rbx], 0
        lea rax, [popup]
        cmp byte[rax], 0
        je cmm_LBB24_17
        mov byte[rax], 0
        jmp cmm_LBB24_26
cmm_LBB24_16:
        call wv_receive_launch
        jmp cmm_LBB24_26
cmm_LBB24_17:
        call wv_clear_hover
        mov ecx, eax
        xor eax, eax
        cmp ecx, 1
        adc eax, 1
        jmp cmm_LBB24_28
cmm_LBB24_18:
        lea rax, [hover_point]
        or dword[rax], -1
        call read_browser_key
        mov rdi, rax
        call ProcessKeyEvent
cmm_LBB24_26:
        push 1
cmm_LBB24_27:
        pop rax
cmm_LBB24_28:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB24_19:
        call read_side
        cmp eax, 16
        je cmm_LBB24_25
        cmp eax, 8
        jne cmm_LBB24_24
        call wv_history_back
        jmp cmm_LBB24_26
cmm_LBB24_22:
        call read_wheel
        mov rcx, rax
        shr rcx, 48
        add ecx, -65
        lea rdx, [page_view_h]
        cmp ecx, dword[rdx]
        jae cmm_LBB24_24
        lea rcx, [popup]
        mov byte[rcx], 0
        imul edi, eax, 48
        call page_scroll
        jmp cmm_LBB24_26
cmm_LBB24_24:
        xor eax, eax
        jmp cmm_LBB24_28
cmm_LBB24_25:
        call wv_history_forward
        jmp cmm_LBB24_26
draw_window:
        push rbp
        mov rbp, rsp
        lea rax, [drag_kind]
        cmp byte[rax], 0
        jne cmm_LBB25_2
        call wv_pump_images
cmm_LBB25_2:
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
        je cmm_LBB26_15
        push 4
        pop rdi
        call wv_disk_cache
        test ebx, ebx
        je cmm_LBB26_3
        lea rdi, [home_uri]
        xor esi, esi
        call wv_navigate_with_mode
        lea rax, [address_limit]
        lea rcx, [message]
        mov qword[rcx], rax
        jmp cmm_LBB26_4
cmm_LBB26_15:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB26_3:
        lea rax, [source_mode]
        movzx esi, byte[rax]
        lea rdi, [address]
        call wv_navigate_with_mode
cmm_LBB26_4:
        lea r14, [dialog_pid]
        lea r15, [phase]
        lea r12, [asset_mode]
        lea rbx, [dialog_path]
cmm_LBB26_5:
        call draw_window
cmm_LBB26_6:
        cmp qword[r14], 0
        je cmm_LBB26_9
        call wv_poll_file_dialog
        test eax, eax
        jne cmm_LBB26_8
cmm_LBB26_9:
        call WaitBrowserEvent
        cmp eax, 2
        je cmm_LBB26_11
        cmp eax, 1
        je cmm_LBB26_5
        jmp cmm_LBB26_6
cmm_LBB26_11:
        mov eax, dword[r15]
        add eax, -5
        cmp eax, -3
        jb cmm_LBB26_6
        call wv_advance_download
        cmp dword[r15], 5
        mov al, byte[r12]
        jne cmm_LBB26_5
        test al, al
        jne cmm_LBB26_5
        call wv_display_document
        jmp cmm_LBB26_5
cmm_LBB26_8:
        mov rdi, rbx
        xor esi, esi
        call wv_navigate_with_mode
        jmp cmm_LBB26_5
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
