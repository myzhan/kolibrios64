; The ring's head is the next write slot. Changes to the input line never
; affect stored commands, and repeated commands retain their first entry.
save_history:
        mov     edx,[used]
        test    edx,edx
        jz      .done
        lea     rsi,[command]
        mov     ecx,edx
.nonblank:
        lodsb
        cmp     al,' '
        je      .space
        cmp     al,9
        jne     .check
.space:
        loop    .nonblank
        ret
.check:
        xor     r8d,r8d
        lea     r9,[history_sizes]
.next:
        cmp     r8d,[history_count]
        jae     .store
        cmp     [r9+r8*4],edx
        jne     .advance
        imul    eax,r8d,COMMAND_MAX+1
        lea     rdi,[history_lines]
        add     rdi,rax
        lea     rsi,[command]
        mov     ecx,edx
        repe cmpsb
        je      .done
.advance:
        inc     r8d
        jmp     .next
.store:
        mov     eax,[history_head]
        mov     [r9+rax*4],edx
        imul    ecx,eax,COMMAND_MAX+1
        lea     rdi,[history_lines]
        add     rdi,rcx
        lea     rsi,[command]
        lea     ecx,[rdx+1]
        rep movsb
        inc     eax
        cmp     eax,HISTORY_LIMIT
        jne     .head
        xor     eax,eax
.head:
        mov     [history_head],eax
        cmp     dword [history_count],HISTORY_LIMIT
        jae     .done
        inc     dword [history_count]
.done:
        ret

; Interpret only the two ANSI sequences used for local history recall.
; Carry means the byte was consumed, otherwise AL remains the input.
history_key:
        cmp     al,27
        je      .escape
        cmp     byte [key_sequence],1
        jne     .cursor
        mov     byte [key_sequence],0
        cmp     al,'['
        jne     .literal
        mov     byte [key_sequence],2
        stc
        ret
.cursor:
        cmp     byte [key_sequence],2
        jne     .literal
        mov     byte [key_sequence],0
        cmp     al,'A'
        je      .older
        cmp     al,'B'
        jne     .literal
        mov     eax,[history_age]
        test    eax,eax
        jle     .consumed
        dec     eax
        jmp     .recall
.older:
        mov     eax,[history_age]
        inc     eax
        cmp     eax,[history_count]
        jae     .consumed
.recall:
        mov     [history_age],eax
        call    recall_history
        jmp     .consumed
.escape:
        mov     byte [key_sequence],1
.consumed:
        stc
        ret
.literal:
        clc
        ret

recall_history:
        ; Erase one console glyph for each non-continuation byte.
        lea     rsi,[command]
        xor     r15d,r15d
.count:
        lodsb
        test    al,al
        jz      .erase
        and     al,0xc0
        cmp     al,0x80
        je      .count
        inc     r15d
        jmp     .count
.erase:
        test    r15d,r15d
        jz      .load
        lea     rdi,[data]
        mov     edx,READ_CHUNK
        cmp     r15d,edx
        cmovb   edx,r15d
        mov     ecx,edx
        mov     al,8
        rep stosb
        sub     r15d,edx
        lea     rsi,[data]
        call    write_bytes
        jmp     .erase
.load:
        mov     eax,[history_age]
        call    history_index
        lea     rdi,[command]
        mov     ecx,[rdx+rax*4]
        mov     [used],ecx
        inc     ecx
        rep movsb
        mov     byte [command_overflow],0
        lea     rsi,[command]
        jmp     write_z

; EAX = age from the latest command. Return slot in EAX, line in RSI
; and metadata base in RDX.
history_index:
        mov     ecx,[history_head]
        dec     ecx
        sub     ecx,eax
        jns     .index
        add     ecx,HISTORY_LIMIT
.index:
        mov     eax,ecx
        imul    ecx,COMMAND_MAX+1
        lea     rsi,[history_lines]
        add     rsi,rcx
        lea     rdx,[history_sizes]
        ret

cmd_history:
        mov     r15d,[history_count]
.next:
        test    r15d,r15d
        jz      .done
        dec     r15d
        mov     eax,r15d
        call    history_index
        call    write_z
        call    newline
        jmp     .next
.done:
        ret
