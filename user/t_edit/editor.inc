include '../common/ini.inc'
include 'syntax.inc'

; The original English distribution installs seven data files. Only use
; configured basenames from this list, never a path supplied by an INI.
te_ini_path db '/KOLIBRIOS/UTILS/TEDIT/T_EDIT.INI',0
te_options db 'Options',0
te_paths dq te_default,te_asm,te_cpp,te_cla,te_def,te_html,te_ini
TE_COUNT = ($-te_paths)/8
TE_DIR equ '/KOLIBRIOS/UTILS/TEDIT/INFO/'
te_default db TE_DIR
te_default.name_len = $-te_default
        db 'default.syn',0
te_asm db TE_DIR,'asm.syn',0
te_cpp db TE_DIR,'cpp_dar.syn',0
te_cla db TE_DIR,'cpp_cla.syn',0
te_def db TE_DIR,'cpp_def.syn',0
te_html db TE_DIR,'html.syn',0
te_ini db TE_DIR,'ini.syn',0
te_ext_keys:
repeat 10
        db 'ext_','0'+%-1,0
end repeat
te_syn_keys:
repeat 10
        db 'syntax_','0'+%-1,0
end repeat

; Compare a trimmed INI span RSI/ECX to the terminated string at RDI.
te_equal:
        xor     edx,edx
.loop:
        cmp     edx,ecx
        jae     .end
        mov     al,[rdi+rdx]
        test    al,al
        jz      .miss
        cmp     al,[rsi+rdx]
        je      .next
        or      al,32
        sub     al,'a'
        cmp     al,25
        ja      .miss
        mov     al,[rsi+rdx]
        xor     al,[rdi+rdx]
        cmp     al,32
        jne     .miss
.next:
        inc     edx
        jmp     .loop
.end:
        cmp     byte [rdi+rdx],0
        ret
.miss:
        or      eax,1
        ret

te_get:
        lea     rdi,[te_config]
        mov     ecx,[te_bytes]
        lea     rsi,[te_options]
        jmp     ini_value

te_detect:
        mov     byte [rbp+t_lang],0
        lea     rsi,[rbp+t_name]
        xor     r8d,r8d
.loop:
        lodsb
        cmp     al,'.'
        cmove   r8,rsi
        cmp     al,'/'
        jne     .path
        xor     r8d,r8d
.path:
        test    al,al
        jnz     .loop
        test    r8,r8
        jz      .ret
        push    rbx
        push    r12
        push    r13
        mov     r12,r8
        xor     r13d,r13d
.ext:
        imul    eax,r13d,6
        lea     rdx,[te_ext_keys]
        add     rdx,rax
        call    te_get
        jc      .next
        mov     rdi,r12
        call    te_equal
        jne     .next
        imul    eax,r13d,9
        lea     rdx,[te_syn_keys]
        add     rdx,rax
        call    te_get
        jc      .next
        xor     ebx,ebx
.name:
        lea     rax,[te_paths]
        mov     rdi,[rax+rbx*8]
        add     rdi,te_default.name_len
        call    te_equal
        je      .found
        inc     ebx
        cmp     ebx,TE_COUNT
        jb      .name
.next:
        inc     r13d
        cmp     r13d,10
        jb      .ext
        jmp     .done
.found:
        mov     [rbp+t_lang],bl
.done:
        pop     r13
        pop     r12
        pop     rbx
.ret:
        ret

; Called once per redraw. Re-index only when the selected syntax changes,
; recolor on document mutations or tab switches. One byte per source byte.
te_prepare:
        movzx   eax,byte [rbp+t_lang]
        cmp     eax,[te_loaded]
        je      .ready
        mov     [te_loaded],eax
        mov     byte [te_dirty],1
        cmp     eax,TE_COUNT
        jae     .plain
        lea     rdx,[te_paths]
        mov     rdi,[rdx+rax*8]
        lea     rsi,[te_table]
        mov     edx,65536
        call    load_bounded
        test    rax,rax
        js      .plain
        mov     esi,eax
        lea     rdi,[te_table]
        lea     rdx,[te_links]
        call    te_index
        test    eax,eax
        jnz     .ready
.plain:
        lea     rdi,[te_table]
        lea     rsi,[te_fallback]
        mov     ecx,9
        rep movsd
        lea     rdi,[te_links]
        xor     eax,eax
        mov     ecx,256
        rep stosd
.ready:
        cmp     byte [te_dirty],0
        je      .done
        lea     rdi,[te_table]
        lea     rsi,[te_links]
        mov     rdx,[rbp+t_buf]
        mov     ecx,[rbp+t_len]
        mov     r8,[te_ink]
        call    te_color
        mov     byte [te_dirty],0
.done:
        ret
te_fallback dd 1,0,0xffd000,0,0x1c1c1c,0xc0c0c0,0x3e3d32,0x808080,0xd0d0d0
te_cycle:
        movzx   eax,byte [rbp+t_lang]
        inc     eax
        cmp     eax,TE_COUNT
        jb      .set
        xor     eax,eax
.set:
        mov     [rbp+t_lang],al
        ret
te_plain:
        mov     byte [rbp+t_lang],TE_COUNT
        ret

; F1 opens a filtered view of the active syntax file. Reuse the editor's
; input buffer, selection and undo path for insertion.
TE_KEYWORDS = 11
te_keywords:
        mov     dword [te_choice],0
        mov     eax,TE_KEYWORDS
        lea     rsi,[empty]
        jmp     start_prompt
te_key:
        cmp     dl,1
        je      prompt_key.cancel
        cmp     dl,0x1c
        je      .insert
        cmp     dl,0x48
        je      .up
        cmp     dl,0x50
        je      .down
        mov     dword [te_choice],0
        jmp     prompt_key.input
.up:
        cmp     dword [te_choice],0
        jz      .done
        dec     dword [te_choice]
        ret
.down:
        mov     eax,[te_choice]
        inc     eax
        cmp     eax,[te_matches]
        jae     .done
        mov     [te_choice],eax
.done:
        ret
.insert:
        mov     eax,[te_choice]
        cmp     eax,[te_matches]
        jae     .done
        and     eax,7
        imul    eax,41
        lea     rsi,[te_rows]
        add     rsi,rax
        mov     rdi,rsi
        xor     eax,eax
        mov     ecx,41
        repne scasb
        mov     dword [mode],0
        sub     rdi,rsi
        lea     ecx,[rdi-1]
        jmp     insert_text

te_browser:
        lea     rdi,[te_table]
        lea     rsi,[input_text]
        mov     edx,[te_choice]
        lea     rcx,[te_rows]
        call    te_filter
        mov     [te_matches],eax
        canvas_box 122,109,410,237,0xeaeaea
        canvas_text 135,120,0,te_search
        canvas_box 134,144,380,22,0xffffff
        lea     rcx,[input_text]
        mov     eax,45
        call    path_display_tail
        mov     edi,138
        mov     esi,147
        xor     edx,edx
        call    draw_text
        mov     r12d,[te_choice]
        and     r12d,not 7
        lea     r13,[te_rows]
        mov     r14d,174
.row:
        cmp     r12d,[te_matches]
        jae     present_canvas
        cmp     r12d,[te_choice]
        jne     .label
        canvas_box 134,r14d,380,18,0xa5caef
.label:
        mov     edi,138
        mov     esi,r14d
        xor     edx,edx
        mov     rcx,r13
        call    draw_text
        inc     r12d
        add     r13,41
        add     r14d,20
        test    r12d,7
        jnz     .row
        jmp     present_canvas
te_search db 'Search in keywords   Up/Down   Enter to insert',0
