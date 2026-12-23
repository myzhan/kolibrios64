include '../common/ini.inc'
include 'syntax.inc'

; Keep the built-in tables in toolbar order. The ten original
; extension associations can also select a custom SYN basename.
te_ini_path db '/KOLIBRIOS/UTILS/TEDIT/T_EDIT.INI',0
te_options db 'Options',0
te_paths dq te_default,te_asm,te_cpp,te_cla,te_def,te_html,te_ini,te_voc,te_win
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
te_voc db TE_DIR,'voc_eng_rus.syn',0
te_win db TE_DIR,'win_const.syn',0
te_settings db '/SETTINGS/TEDIT/'
te_settings.length = $-te_settings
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

; Re-read syntax associations without reloading (or discarding) any text.
te_read_config:
        mov     dword [te_loaded],-1
        lea     rdi,[te_ini_path]
        lea     rsi,[te_config]
        mov     edx,4096
        call    load_bounded
        test    rax,rax
        jns     .store
        xor     eax,eax
.store:
        mov     [te_bytes],eax
        ret

te_reload:
        call    te_read_config
        lea     rbp,[tabs]
.next:
        cmp     byte [rbp+t_used],0
        je      .skip
        call    te_detect
.skip:
        add     rbp,TAB_BYTES
        lea     rax,[tabs+TABS*TAB_BYTES]
        cmp     rbp,rax
        jb      .next
        mov     rbp,[active]
        ret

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
        ; Never accept a directory component or an embedded NUL in syntax_N.
        cmp     ecx,5
        jb      .next
        cmp     ecx,255
        ja      .next
        mov     eax,[rsi+rcx-4]
        or      eax,0x20202000
        cmp     eax,'.syn'
        jne     .next
        xor     edx,edx
.validate:
        mov     al,[rsi+rdx]
        cmp     al,32
        jb      .next
        cmp     al,'/'
        je      .next
        cmp     al,92
        je      .next
        cmp     al,':'
        je      .next
        inc     edx
        cmp     edx,ecx
        jb      .validate
        imul    eax,r13d,288
        lea     rdi,[te_custom]
        add     rdi,rax
        push    rsi
        push    rcx
        lea     rsi,[te_default]
        mov     ecx,te_default.name_len
        rep movsb
        pop     rcx
        pop     rsi
        rep movsb
        mov     byte [rdi],0
        lea     ebx,[r13+TE_COUNT+1]
        jmp     .found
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
        mov     rsi,[te_buffer]
        test    rsi,rsi
        jz      .select
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,10
        syscall
        mov     qword [te_buffer],0
.select:
        mov     eax,[te_loaded]
        cmp     eax,TE_COUNT
        je      .plain
        ja      .custom
        lea     rdx,[te_paths]
        mov     rdx,[rdx+rax*8]
        jmp     .lookup
.custom:
        sub     eax,TE_COUNT+1
        cmp     eax,10
        jae     .plain
        imul    eax,288
        lea     rdx,[te_custom]
        add     rdx,rax
.lookup:
        ; A user table can shadow the installed, read-only copy.
        lea     rdi,[te_override]
        lea     rsi,[te_settings]
        mov     ecx,te_settings.length
        rep movsb
        lea     rsi,[rdx+te_default.name_len]
.copy:
        lodsb
        stosb
        test    al,al
        jnz     .copy
        push    rdx
        lea     rsi,[te_override]
        call    .load
        pop     rsi
        test    rax,rax
        jg      .loaded
        call    .load
        test    rax,rax
        jle     .plain
.loaded:
        mov     [te_buffer],rax
        cmp     rdx,TE_SYN_MAX
        ja      .invalid
        mov     [te_size],edx
        mov     esi,edx
        mov     rdi,rax
        lea     rdx,[te_links]
        call    te_index
        test    eax,eax
        jz      .invalid
        ; Only the paint header and palette need a fixed address.
        mov     rsi,[te_buffer]
        mov     ecx,[rsi]
        add     ecx,8
        lea     rdi,[te_table]
        rep movsd
        jmp     .ready
.load:
        mov     edi,PROCESS_LOAD_FILE
        mov     eax,10
        syscall
        ret
.invalid:
        mov     rsi,[te_buffer]
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,10
        syscall
        mov     qword [te_buffer],0
.plain:
        mov     dword [te_size],36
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
        call    te_active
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
te_click:
        sub     edi,134
        cmp     edi,380
        jae     .out
        sub     esi,174
        cmp     esi,160
        jae     .out
        mov     eax,esi
        xor     edx,edx
        mov     ecx,20
        div     ecx
        mov     ecx,[te_choice]
        and     ecx,not 7
        add     eax,ecx
        cmp     eax,[te_matches]
        jae     .out
        cmp     eax,[te_choice]
        je      te_key.insert
        mov     [te_choice],eax
.out:
        ret

te_key:
        cmp     dl,1
        je      prompt_key.cancel
        cmp     dl,0x1c
        je      .insert
        cmp     dl,0x49
        je      .previous
        cmp     dl,0x51
        je      .next
        cmp     dl,0x48
        je      .up
        cmp     dl,0x50
        je      .down
        mov     dword [te_choice],0
        jmp     prompt_key.input
.previous:
        xor     eax,eax
        mov     ecx,[te_choice]
        sub     ecx,8
        cmovnc  eax,ecx
        jmp     .select
.next:
        mov     eax,[te_matches]
        test    eax,eax
        jz      .done
        dec     eax
        mov     ecx,[te_choice]
        add     ecx,8
        cmp     ecx,eax
        cmovb   eax,ecx
.select:
        mov     [te_choice],eax
        ret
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

te_active:
        mov     rdi,[te_buffer]
        test    rdi,rdi
        jnz     .done
        lea     rdi,[te_table]
.done:
        ret

te_browser:
        call    te_active
        lea     rsi,[input_text]
        mov     edx,[te_choice]
        lea     rcx,[te_rows]
        mov     r8d,[te_size]
        lea     r9,[te_help]
        call    te_filter
        mov     [te_matches],eax
        mov     eax,237
        cmp     byte [te_help],0
        je      .box
        add     eax,72
.box:
        mov     r14d,eax
        canvas_box 122,109,410,r14d,0xeaeaea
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
        jae     .help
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
.help:
        lea     r12,[te_help]
        mov     r13d,0x203050
        mov     dword [paint_y],340
.line:
        mov     r14d,138
.char:
        movzx   eax,byte [r12]
        test    al,al
        jz      present_canvas
        mov     edi,r14d
        call    draw_doc_glyph.oem
        inc     r12
        add     r14d,8
        cmp     r14d,138+46*8
        jb      .char
        add     dword [paint_y],18
        cmp     dword [paint_y],340+4*18
        jb      .line
        jmp     present_canvas
te_search db 'Search keywords   Arrows/PgUp/PgDn   Enter',0
