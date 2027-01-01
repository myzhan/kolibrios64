; Reader.Dispatch(op,a,b,c,d,e,f). OB07 AMD64 consumes seven stack
; arguments (ret 56). Preserve nonvolatile registers across both ABIs.
reader_call:
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        push    r10
        push    r9
        push    r8
        push    rcx
        push    rdx
        push    rsi
        push    rdi
        call    [reader_proc]
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
        ret

; Reflow computes the visible starts against the current KF font widths.
reflow:
        xor     edi,edi
        mov     rsi,[text_ptr]
        mov     rdx,[style_ptr]
        lea     rcx,[widths]
        mov     r8,[lines_ptr]
        mov     r9d,[length]
        mov     r10d,RIGHT_X-6-LEFT_X
        call    reader_call
        test    rax,rax
        js      .bad
        mov     [line_count],eax
        mov     eax,1
        ret
.bad:
        xor     eax,eax
        ret

clamp_line:
        xor     edx, edx
        mov     ecx, [line_count]
        sub     ecx, [visible]
        cmovs   ecx, edx
        cmp     eax, ecx
        cmova   eax, ecx
        ret

; EAX offset -> line, by binary search over monotonic start offsets.
line_for_offset:
        mov     r8d,eax
        mov     edi,1
        mov     rsi,[lines_ptr]
        mov     edx,[line_count]
        mov     ecx,[visible]
        jmp     reader_call

; EAX text offset. Remember the prior document location when it changes.
jump_offset:
        call    line_for_offset
        cmp     eax, [first_line]
        je      .done
        push    rax
        lea     rdi, [back_stack]
        lea     rsi, [back_count]
        call    push_location
        pop     rax
        mov     [first_line], eax
        mov     dword [forward_count], 0
.done:
        ret

push_location:
        mov     edx, [rsi]
        cmp     edx, 64
        jb      .append
        push    rsi
        push    rdi
        lea     rsi, [rdi+4]
        mov     ecx, 63
        rep     movsd
        pop     rdi
        pop     rsi
        dec     edx
.append:
        mov     eax, [first_line]
        mov     r8, [lines_ptr]
        mov     eax, [r8+rax*4]
        mov     [rdi+rdx*4], eax
        inc     edx
        mov     [rsi], edx
        ret

; RDI stack, RSI count to pop. RDX/RCX destination stack and count.
history_move:
        mov     eax, [rsi]
        test    eax, eax
        jz      .done
        dec     eax
        mov     [rsi], eax
        mov     eax, [rdi+rax*4]
        push    rax
        mov     rdi, rdx
        mov     rsi, rcx
        call    push_location
        pop     rax
        call    line_for_offset
        mov     [first_line], eax
.done:
        ret

; EDX selected directory/title index -> EDX first visible list index.
list_top:
        push    rax
        xor     eax, eax
        inc     edx
        sub     edx, [visible]
        cmovs   edx, eax
        pop     rax
        ret

; EAX starting position, ECX signed step. Reader.Find returns a byte
; offset into the rendered body, or -1 if no indexed candidate matched.
find_text:
        cmp     dword [search_len],0
        je      .done
        movsxd  r9,eax
        movsxd  r10,ecx
        mov     edi,2
        mov     rsi,[text_ptr]
        mov     edx,[length]
        lea     rcx,[search_word]
        mov     r8d,[search_len]
        call    reader_call
        test    rax,rax
        js      .missing
        mov     [match_pos],eax
        mov     dword [query_active],1
        jmp     jump_offset
.missing:
        mov     dword [query_active],2
.done:
        ret
