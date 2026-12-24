; FB2READ DOM.Save / Load. The book key is its file size and byte sum.
; K64 stores offsets in the parsed text rather than Oberon XML tag numbers.
; Record fields: signature, size, sum, text length, offset, point size,
; night mode, two 16-bit stack depths, two offset stacks and a link bitmap.
; Load again before publication so other readers' recent books are retained.
history_read:
        lea     rdi,[history_path]
        cmp     byte [rdi],0
        je      .bad
        lea     rsi,[history_data]
        mov     edx,HISTORY_CAPACITY
        call    load_bounded
        mov     dword [history_write_op],0       ; atomic replacement
        cmp     rax,-3                          ; missing file
        jne     .check
        mov     dword [history_write_op],5       ; exclusive creation
        xor     eax,eax
.check:
        cmp     rax,HISTORY_CAPACITY
        ja      .bad
        mov     [history_bytes],eax
        lea     rsi,[history_data]
        xor     ebx,ebx                         ; matching record, if any
.next:
        test    eax,eax
        jz      .done
        sub     eax,HISTORY_RECORD
        jc      .bad
        cmp     dword [rsi],'FBH1'
        jne     .bad
        mov     rdx,[book_key]
        cmp     [rsi+4],rdx
        jne     .skip
        mov     edx,[length]
        cmp     [rsi+12],edx
        cmove   rbx,rsi
.skip:
        add     rsi,HISTORY_RECORD
        jmp     .next
.done:
        clc
        ret
.bad:
        stc
        ret

; Validate the entire offset set before publishing any state.
history_restore:
        call    history_read
        jc      .done
        test    rbx,rbx
        jz      .done
        mov     r15,rbx
        mov     edx,[length]
        cmp     [rbx+16],edx
        jae     .done
        movzx   eax,word [rbx+28]
        movzx   ecx,word [rbx+30]
        cmp     eax,64
        ja      .done
        cmp     ecx,64
        ja      .done
        mov     ecx,128
.validate:
        cmp     [rbx+28+rcx*4],edx
        ja      .done
        loop    .validate
        mov     eax,[rbx+20]
        cmp     eax,10
        jb      .done
        cmp     eax,20
        ja      .done
        test    al,1
        jnz     .done
        xchg    eax,[font_size]
        push    rax
        push    r15
        call    prepare_font
        pop     r15
        pop     rcx
        test    eax,eax
        jnz     .position
        mov     [font_size],ecx
.position:
        mov     eax,[r15+16]
        mov     [resume_offset],eax
        mov     eax,[r15+24]
        and     eax,1
        mov     [night],eax
        movzx   ecx,word [r15+28]
        mov     [back_count],ecx
        lea     rsi,[r15+32]
        lea     rdi,[back_stack]
        rep movsd
        movzx   ecx,word [r15+30]
        mov     [forward_count],ecx
        lea     rsi,[r15+288]
        lea     rdi,[forward_stack]
        rep movsd
        lea     r12,[links]
        xor     r13d,r13d
.links:
        cmp     r13d,[link_count]
        jae     .done
        movzx   eax,word [r12+20]
        bt      [r15+544],eax
        jnc     .next
        call    mark_visited
.next:
        inc     r13d
        add     r12,24
        jmp     .links
.done:
        ret

history_save:
        cmp     dword [line_count],0
        je      .done
        cmp     qword [msg],0
        jne     .done
        call    history_read
        jc      .done
        lea     rdi,[history_data]
        mov     ecx,[history_bytes]
        test    rbx,rbx
        jnz     .drop
        cmp     ecx,HISTORY_CAPACITY
        jb      .append
        mov     rbx,rdi                         ; evict oldest
.drop:
        add     rdi,rcx
        mov     rcx,rdi
        mov     rdi,rbx
        lea     rsi,[rbx+HISTORY_RECORD]
        sub     rcx,rsi
        rep movsb
        sub     dword [history_bytes],HISTORY_RECORD
        jmp     .record
.append:
        add     rdi,rcx
.record:
        mov     rbx,rdi
        xor     eax,eax
        mov     ecx,HISTORY_RECORD/8
        rep stosq
        mov     dword [rbx],'FBH1'
        mov     rax,[book_key]
        mov     [rbx+4],rax
        mov     eax,[length]
        mov     [rbx+12],eax
        mov     rsi,[lines_ptr]
        mov     eax,[first_line]
        mov     eax,[rsi+rax*4]
        mov     [rbx+16],eax
        mov     eax,[font_size]
        mov     [rbx+20],eax
        mov     eax,[night]
        mov     [rbx+24],eax
        mov     ecx,[back_count]
        mov     [rbx+28],cx
        lea     rdi,[rbx+32]
        lea     rsi,[back_stack]
        rep movsd
        mov     ecx,[forward_count]
        mov     [rbx+30],cx
        lea     rdi,[rbx+288]
        lea     rsi,[forward_stack]
        rep movsd
        lea     rsi,[links]
        mov     rdi,[style_ptr]
        xor     ecx,ecx
.links:
        cmp     ecx,[link_count]
        jae     .write
        mov     eax,[rsi+12]
        cmp     eax,[rsi+16]
        jae     .next
        test    byte [rdi+rax],VISITED
        jz      .next
        movzx   eax,word [rsi+20]
        bts     [rbx+544],eax
.next:
        inc     ecx
        add     rsi,24
        jmp     .links
.write:
        mov     r10d,[history_bytes]
        add     r10d,HISTORY_RECORD
        lea     rsi,[history_path]
        lea     rdx,[history_data]
        mov     edi,[history_write_op]
        mov     eax,11
        syscall
.done:
        ret
