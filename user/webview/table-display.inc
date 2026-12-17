; Build the role map only when CSS or inline declarations mention tables.
; Even a closing </div> must select the same table operation on every pass.
assert T_TABLE=20 & T_ROW=21 & T_CELL=22 & T_H4=27 & T_ROWGROUP=39
css_table_tag:
        cmp     byte [css_hidden],0
        jne     .done
        cmp     byte [sheet_table_ready],0
        jne     .ready
        call    css_table_prepare
.ready:
        cmp     byte [sheet_table_ready],2
        jne     .done
        cmp     r14d,T_TABLE
        je      .done
        cmp     r14d,T_TABLE_HEADER
        je      .done
        mov     rdi,[sheet_tree]
        mov     rsi,[attrs]
        sub     rsi,[raw]
        movzx   edx,byte [close_tag]
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_table_tag
        mov     rsp,rbx
        pop     rbx
        test    eax,eax
        cmovnz  r14d,eax
.done:
        ret

css_table_prepare:
        mov     byte [sheet_table_ready],1
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        mov     rdi,[sheet_tree]
        lea     rsi,[sheet_text]
        mov     edx,[sheet_used]
        call    wv_table_needed
        mov     rsp,rbx
        pop     rbx
        test    eax,eax
        jz      .done
        push    rbx
        push    r12
        push    r14
        push    qword [attrs]
        push    qword [tag_end]
        mov     eax,[depth]
        push    rax
        sub     rsp,65*16
        mov     rdi,rsp
        lea     rsi,[sheet_nodes]
        mov     ecx,65*2
        rep     movsq
        mov     rbx,rsp
        xor     r12d,r12d
.next:
        mov     rdi,[sheet_tree]
        mov     rsi,[raw]
        lea     rdx,[sheet_nodes]
        mov     ecx,r12d
        mov     r8d,[sheet_table_role]
        movzx   r9d,byte [sheet_has_display]
        and     rsp,-16
        call    wv_table_node
        mov     rsp,rbx
        mov     r12d,eax
        shr     rax,32
        test    r12d,r12d
        jz      .finish
        mov     [depth],eax
        mov     rax,[sheet_self]
        mov     [attrs],rax
        mov     rax,[sheet_self+8]
        mov     [tag_end],rax
        mov     dword [sheet_table_role],0
        lea     rax,[css_table_properties]
        call    apply_style_properties
        jmp     .next
.finish:
        test    eax,eax
        jz      .restore
        mov     byte [sheet_table_ready],2
.restore:
        mov     rsi,rsp
        lea     rdi,[sheet_nodes]
        mov     ecx,65*2
        rep     movsq
        add     rsp,65*16
        pop     rax
        mov     [depth],eax
        pop     qword [tag_end]
        pop     qword [attrs]
        pop     r14
        pop     r12
        pop     rbx
        mov     qword [sheet_cached],0
.done:
        ret

css_table_properties:
        dd sheet_display_key-css_table_properties,css_table_display-css_table_properties
        dd 0
css_table_roles:
        db T_TABLE,'table',0,T_TABLE,'inline-table',0
        db T_ROW,'table-row',0,T_CELL,'table-cell',0
        db T_ROWGROUP,'table-row-group',0,T_ROWGROUP,'table-header-group',0
        db T_ROWGROUP,'table-footer-group',0,T_H4,'table-caption',0,0
css_table_display:
        lea     rdi,[css_table_roles]
.next:
        movzx   r11d,byte [rdi]
        test    r11d,r11d
        jz      .set
        inc     rdi
        call    style_word_equals
        je      .set
.skip:
        cmp     byte [rdi],0
        lea     rdi,[rdi+1]
        jne     .skip
        jmp     .next
.set:
        mov     [sheet_table_role],r11d
        ret
