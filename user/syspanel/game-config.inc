; Parse the FAT32 Game Center configuration. Publish only complete, bounded
; tables. The packaged stock catalogue remains available on a damaged volume.
load_game_catalog:
        mov     rdi, [config_file]
        lea     rsi, [game_ini]
        mov     edx, 8192
        call    load_bounded
        test    rax, rax
        jle     .done
        lea     r15, [game_ini]
        mov     byte [r15 + rax], 0
        mov     dword [ini_y], VIEW_TOP
        mov     dword [ini_default], 35
        mov     r14d, -1                ; -1 outside any game section
.line:
        mov     al, [r15]
        test    al, al
        jz      .publish
        inc     r15
        cmp     al, ' '
        jbe     .line
        lea     r12, [r15 - 1]
.end:
        mov     al, [r15]
        test    al, al
        jz      .parse
        inc     r15
        cmp     al, 10
        je      .newline
        cmp     al, 13
        jne     .end
.newline:
        mov     byte [r15 - 1], 0
.parse:
        cmp     byte [r12], ';'
        je      .line
        cmp     byte [r12], '#'
        je      .line
        cmp     byte [r12], '['
        jne     .pair
        lea     rsi, [r12 + 1]
        mov     rdi, rsi
.section_end:
        mov     al, [rdi]
        test    al, al
        jz      .line
        cmp     al, ']'
        je      .section
        inc     rdi
        jmp     .section_end
.section:
        mov     byte [rdi], 0
        sub     rdi, rsi
        mov     r13d, edi
        cmp     r13d, 60
        ja      .done
        call    .finish_group
        mov     r14d, -1
        lea     rcx, [r12 + 1]
        lea     rdx, [config_section]
        call    game_string_equal
        je      .line
        mov     r14d, [ini_group]
        cmp     r14d, 16
        jae     .done
        imul    eax, r14d, 16
        lea     rdi, [game_groups]
        add     rdi, rax
        mov     eax, [ini_y]
        stosd
        mov     eax, r13d
        stosd
        lea     rax, [r12 + 1]
        stosq
        mov     eax, [ini_count]
        mov     [ini_group_start], eax
        add     dword [ini_y], 29
        inc     dword [ini_group]
        jmp     .line
.pair:
        mov     rbx, r12
.find_eq:
        mov     al, [rbx]
        test    al, al
        jz      .line
        inc     rbx
        cmp     al, '='
        jne     .find_eq
        mov     byte [rbx-1], 0         ; name at R12, value at RBX
        test    r14d, r14d
        jns     .item
        mov     rcx, r12
        lea     rdx, [config_title]
        call    game_string_equal
        jne     .try_default
        mov     [ini_heading], rbx
        jmp     .line
.try_default:
        mov     rcx, r12
        lea     rdx, [config_icon]
        call    game_string_equal
        jne     .size_key
        mov     rsi, rbx
        call    .icon_number
        mov     [ini_default], eax
        jmp     .line
.size_key:
        lea     rdx,[config_width]
        mov     rcx,r12
        call    game_string_equal
        lea     rdi,[panel_width]
        mov     r10d,360
        mov     r11d,CLIENT_W
        je      .size_value
        lea     rdx,[config_cell_w]
        mov     rcx,r12
        call    game_string_equal
        lea     rdi,[cell_width]
        mov     r10d,72
        mov     r11d,120
        je      .size_value
        lea     rdx,[config_cell_h]
        mov     rcx,r12
        call    game_string_equal
        jne     .line
        lea     rdi,[cell_height]
        mov     r10d,68
        mov     r11d,128
.size_value:
        cmp     dword [ini_count],0
        jne     .line
        mov     rsi,rbx
        xor     eax,eax
.size_digit:
        movzx   edx,byte [rsi]
        test    edx,edx
        jz      .size_done
        sub     edx,'0'
        cmp     edx,9
        ja      .line
        imul    eax,10
        add     eax,edx
        cmp     eax,r11d
        ja      .line
        inc     rsi
        jmp     .size_digit
.size_done:
        cmp     eax,r10d
        jb      .line
        mov     [rdi],eax
        mov     eax,[panel_width]
        sub     eax,16
        xor     edx,edx
        div     dword [cell_width]
        mov     [columns],eax
        jmp     .line
.item:
        mov     eax, [ini_count]
        cmp     eax, 96
        jae     .done
        imul    eax, 40
        lea     r13, [game_rows]
        add     r13, rax
        mov     eax, [ini_count]
        sub     eax, [ini_group_start]
        xor     edx,edx
        div     dword [columns]
        imul    edx,[cell_width]
        add     edx, 6
        mov     [r13], edx
        imul    eax,[cell_height]
        add     eax, [ini_y]
        mov     [r13+4], eax
        mov     eax, [ini_count]
        shl     eax, 5
        lea     rdi, [game_labels]
        add     rdi, rax
        mov     [r13+16], rdi
        lea     rax, [rdi+16]
        mov     [r13+24], rax
        mov     rsi, r12
        mov     ecx, 14
        call    .label
        mov     rdi, [r13+24]
        mov     ecx, 14
        call    .label
        mov     rdi, rbx
        xor     r9d, r9d
.value:
        mov     al, [rdi]
        test    al, al
        jz      .icon
        cmp     al, ','
        cmove   r9, rdi
        inc     rdi
        jmp     .value
.icon:
        mov     eax, [ini_default]
        test    r9, r9
        jz      .set_icon
        mov     byte [r9], 0
        lea     rsi, [r9+1]
        call    .icon_number
.set_icon:
        lea     rdi, [games.icon_offsets]
        mov     eax, [rdi+rax*4]
        mov     [r13+8], eax
        mov     rdi, rbx
.argument:
        mov     al, [rdi]
        test    al, al
        jz      .resolve
        inc     rdi
        cmp     al, '|'
        jne     .argument
        mov     byte [rdi-1], 0
        lea     rax, [game_ini]
        sub     rdi, rax
        mov     [r13+12], edi
.resolve:
        lea     rsi, [games.native_targets]
.alias:
        mov     rdx, [rsi]
        test    rdx, rdx
        jz      .absolute
        mov     rcx, rbx
        call    game_string_equal
        je      .known
        add     rsi, 16
        jmp     .alias
.known:
        mov     rax, [rsi+8]
        mov     [r13+32], rax
        cmp     dword [extra_mode],0
        je      .added
        mov     edx,[r13+12]
        test    edx,edx
        jz      .added
        lea     rdi,[game_ini]
        add     rdi,rdx
        cmp     byte [rdi],'/'
        jne     .added
        lea     rsi,[argument_stat]
        mov     eax,8
        syscall
        test    eax,eax
        jz      .added
        mov     qword [r13+32],0
        jmp     .added
.absolute:
        cmp     byte [rbx], '/'
        je      .probe
        cmp     word [rbx+1],':/'
        jne     .added
.probe:
        mov     rdi,rbx
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .added
        mov     rdi,rax
        push    rdi
        sub     rsp,8
        mov     rsi,rsp
        mov     edx,8
        mov     eax,5
        syscall
        pop     rdx
        pop     rdi
        cmp     rax,8
        jne     .close
        mov     rax,'K64APP01'
        cmp     rax,rdx
        jne     .close
        mov     [r13+32],rbx
.close:
        mov     eax,6
        syscall
.added:
        inc     dword [ini_count]
        jmp     .line
.publish:
        cmp     dword [ini_count], 0
        je      .done
        call    .finish_group
        lea     rax, [game_rows]
        mov     [item_base], rax
        lea     rax, [game_groups]
        mov     [group_base], rax
        mov     eax, [ini_count]
        mov     [item_count], eax
        mov     eax, [ini_group]
        mov     [group_count], eax
        mov     rax, [ini_heading]
        test    rax, rax
        jz      .geometry
        mov     [panel_name], rax
.geometry:
        mov     ecx, [ini_y]
        sub     ecx, VIEW_BOTTOM
        xor     edx, edx
        test    ecx, ecx
        cmovs   ecx, edx
        mov     [scroll_range], ecx
        add     ecx, VIEW_HEIGHT
        mov     eax, VIEW_HEIGHT*VIEW_HEIGHT
        div     ecx
        mov     [thumb_height], eax
        mov     eax,1
        ret
.done:
        xor     eax,eax
        ret
.finish_group:
        test    r14d, r14d
        js      .finished
        mov     eax, [ini_count]
        sub     eax, [ini_group_start]
        add     eax,[columns]
        dec     eax
        xor     edx,edx
        div     dword [columns]
        imul    eax,[cell_height]
        add     [ini_y], eax
.finished:
        ret
.label:
        mov     al, [rsi]
        test    al, al
        jz      .label_end
        inc     rsi
        stosb
        loop    .label
.label_end:
        mov     byte [rdi], 0
        ret
.icon_number:
        xor     eax, eax
.digit:
        movzx   edx, byte [rsi]
        test    edx, edx
        jz      .number_end
        sub     edx, '0'
        cmp     edx, 9
        ja      .invalid_icon
        imul    eax, 10
        add     eax, edx
        cmp     eax, games.ICON_COUNT
        jae     .invalid_icon
        inc     rsi
        jmp     .digit
.invalid_icon:
        mov     eax, [ini_default]
.number_end:
        ret

; Case-insensitive comparison of NUL-terminated ASCII at RCX and RDX.
game_string_equal:
.next:
        mov     al, [rcx]
        mov     r8b, [rdx]
        cmp     al, 'A'
        jb      .rhs
        cmp     al, 'Z'
        ja      .rhs
        or      al, 0x20
.rhs:
        cmp     r8b, 'A'
        jb      .cmp
        cmp     r8b, 'Z'
        ja      .cmp
        or      r8b, 0x20
.cmp:
        cmp     al, r8b
        jne     .out
        inc     rcx
        inc     rdx
        test    al, al
        jnz     .next
.out:
        ret
config_section db 'Config', 0
config_title db 'title', 0
config_icon db 'default_icon', 0
config_width db 'win_width',0
config_cell_w db 'cell_w',0
config_cell_h db 'cell_h',0
