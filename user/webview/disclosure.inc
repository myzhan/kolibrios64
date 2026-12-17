; The byte offset of an opening tag is stable across image and font reflow.
; The tab stores only deviations from the author's open attribute.
disclosure_tag:
        cmp     r14d,T_SUMMARY
        je      disclosure_summary_tag
        cmp     byte [close_tag],0
        jne     disclosure_end
        mov     edx,[disclosure_depth]
        inc     dword [disclosure_depth]
        cmp     edx,DISCLOSURE_LEVELS
        jae     block_break
        lea     rdi,[disclosure_summary]
        mov     byte [rdi+rdx],0
        mov     rax,[attrs]
        sub     rax,[raw]
        lea     rdi,[disclosure_keys]
        mov     [rdi+rdx*4],eax
        mov     rdi,[active_tab]
        add     rdi,tab_toggles
        mov     ecx,DISCLOSURE_MAX
        repne scasd
        sete    bl
        lea     rsi,[details_open]
        call    attribute
        setc    al
        xor     al,bl
        mov     edx,[disclosure_depth]
        lea     rdi,[disclosure_closed]
        mov     [rdi+rdx-1],al
        test    al,al
        jz      block_break
        mov     [disclosure_hidden],edx
        jmp     block_break

disclosure_end:
        cmp     dword [disclosure_depth],0
        je      tag_done
        dec     dword [disclosure_depth]
        mov     dword [disclosure_hidden],0
        jmp     block_break

; Ignore nested summaries of a collapsed descendant. Keep form slots in
; document order even while invisible so edits survive a subsequent reflow.
disclosure_filter:
        mov     eax,[disclosure_hidden]
        cmp     r14d,T_DETAILS
        jne     .summary
        cmp     byte [close_tag],0
        jne     .end
        inc     dword [disclosure_depth]
        ret
.end:
        cmp     eax,[disclosure_depth]
        je      disclosure_end
        dec     dword [disclosure_depth]
        ret
.summary:
        cmp     r14d,T_SUMMARY
        jne     .other
        cmp     eax,[disclosure_depth]
        jne     tag_done
        cmp     byte [close_tag],0
        jne     tag_done
        ; A hidden summary must not reveal the rest of the closed section.
        call    sheet_visibility
        jnc     .show
        mov     dword [sheet_hidden_depth],0
        mov     dword [skip_tag],T_SUMMARY
        ret
.show:
        mov     dword [disclosure_hidden],0
        jmp     disclosure_summary_tag
.other:
        cmp     r14d,T_SKIP_SCRIPT
        jne     .form
        mov     [skip_tag],r14d
        ret
.form:
        cmp     r14d,T_FORM
        jb      tag_done
        cmp     r14d,T_AREA
        ja      tag_done
        mov     byte [sheet_invisible],1
        jmp     form_tag

disclosure_summary_tag:
        mov     eax,[disclosure_depth]
        dec     eax
        cmp     eax,DISCLOSURE_LEVELS
        jae     block_break
        lea     rdi,[disclosure_summary]
        cmp     byte [close_tag],0
        jne     .end
        mov     byte [rdi+rax],1
        call    block_break
        call    form_label_tag
        mov     rdx,[form_label_open]
        test    rdx,rdx
        jz      tag_done
        mov     eax,[disclosure_depth]
        lea     rdi,[disclosure_keys]
        mov     eax,[rdi+rax*4-4]
        mov     [rdx+fl_disclosure],eax
        ret
.end:
        cmp     byte [rdi+rax],0
        je      tag_done
        mov     byte [rdi+rax],0
        lea     rdi,[disclosure_closed]
        cmp     byte [rdi+rax],0
        je      .finish
        inc     eax
        mov     [disclosure_hidden],eax
.finish:
        call    form_label_end
        jmp     block_break

; EAX is the source offset. A zero entry is free.
disclosure_toggle_key:
        mov     rdi,[active_tab]
        add     rdi,tab_toggles
        mov     ecx,DISCLOSURE_MAX
        repne scasd
        jne     .insert
        mov     dword [rdi-4],0
        ret
.insert:
        mov     edx,eax
        xor     eax,eax
        mov     rdi,[active_tab]
        add     rdi,tab_toggles
        mov     ecx,DISCLOSURE_MAX
        repne scasd
        jne     .done
        mov     [rdi-4],edx
.done:
        ret
details_open db 'open',0
