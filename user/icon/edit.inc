current_icon:
        imul    eax,[selected],ICON_BYTES
        lea     rdi,[items]
        add     rdi,rax
        ret

band:
        call    current_icon
        mov     eax,[rdi+ICON_IMAGE]
        sub     eax,3
        jnc     .positive
        xor     eax,eax
.positive:
        mov     ecx,ICON_COUNT-8
        cmp     eax,ecx
        cmova   eax,ecx
        mov     [cur_band],eax
        ret

signed_grid:
        cmp     ecx,5
        jb      .y
        sub     ecx,10
.y:
        cmp     edx,5
        jb      .done
        sub     edx,10
.done:
        ret

; ECX, EDX = signed column, row. Return EAX index or -1, RDI record.
find_icon:
        xor     eax,eax
        lea     rdi,[items]
.next:
        cmp     eax,[icon_total]
        jae     .empty
        cmp     ecx,[rdi+ICON_X]
        jne     .advance
        cmp     edx,[rdi+ICON_Y]
        je      .done
.advance:
        add     rdi,ICON_BYTES
        inc     eax
        jmp     .next
.empty:
        mov     eax,-1
.done:
        ret

move_icon:
        lea     eax,[rcx+128]
        cmp     eax,255
        ja      invalid
        lea     eax,[rdx+128]
        cmp     eax,255
        ja      invalid
        call    find_icon
        cmp     eax,-1
        je      .place
        cmp     eax,[selected]
        je      .place
        lea     rax,[busy_text]
        jmp     rejected
.place:
        call    current_icon
        mov     dword [rdi+ICON_RESERVED],0
        mov     [rdi+ICON_X],ecx
        mov     [rdi+ICON_Y],edx
        jmp     accepted

; RDI = destination, EAX = signed coordinate.
signed_text:
        test    eax,eax
        jns     format_decimal
        mov     byte [rdi],'-'
        inc     rdi
        neg     eax
        jmp     format_decimal

begin_edit:
        cmp     dword [icon_total],0
        je      cancel
        mov     [editing],eax
        mov     dword [action],0
        mov     qword [message],0
        call    current_icon
        mov     edx,[editing]
        cmp     edx,EDIT_X
        jb      .string
        mov     dword [edit_limit],4
        mov     eax,[rdi+ICON_X]
        cmp     edx,EDIT_Y
        cmove   eax,[rdi+ICON_Y]
        lea     rdi,[field]
        call    signed_text
        jmp     .ready
.string:
        lea     rsi,[field_offsets-4]
        mov     eax,[rsi+rdx*4]
        lea     rsi,[rdi+rax]
        lea     rdi,[field]
        mov     ecx,ICON_TEXT_BYTES-1
        cmp     edx,EDIT_TITLE
        jne     .copy
        mov     ecx,ICON_LABEL_MAX
.copy:
        mov     [edit_limit],ecx
        call    copy_bounded_text
.ready:
        lea     rsi,[field]
        call    field_from_string
        jmp     redraw

finish_edit:
        cmp     dword [editing],0
        jne     .apply
        clc
        ret
.apply:
        call    current_icon
        lea     rsi,[field]
        mov     edx,[editing]
        cmp     edx,EDIT_X
        jae     .number
        cmp     edx,EDIT_PARAM
        je      .write
        cmp     byte [rsi],0
        je      invalid
        cmp     edx,EDIT_PATH
        je      .path
        xor     ecx,ecx
.char:
        mov     al,[rsi+rcx]
        test    al,al
        jz      .write
        cmp     al,127
        jae     invalid
        inc     ecx
        jmp     .char
.path:
        cmp     byte [rsi],'/'
        je      .write
        cmp     word [rsi+1],':/'
        jne     invalid
.write:
        lea     rax,[field_offsets-4]
        mov     eax,[rax+rdx*4]
        add     rdi,rax
        mov     ecx,[input_len]
        rep movsb
        mov     ecx,[edit_limit]
        inc     ecx
        sub     ecx,[input_len]
        xor     eax,eax
        rep stosb
        jmp     accepted
.number:
        xor     r8d,r8d
        cmp     byte [rsi],'-'
        jne     .digits
        inc     rsi
        inc     r8d
.digits:
        cmp     byte [rsi],0
        je      invalid
        xor     ecx,ecx
.next:
        lodsb
        test    al,al
        jz      .sign
        movzx   eax,al
        sub     eax,'0'
        cmp     eax,9
        ja      invalid
        imul    ecx,10
        add     ecx,eax
        jmp     .next
.sign:
        test    r8d,r8d
        jz      .coord
        neg     ecx
.coord:
        cmp     edx,EDIT_X
        mov     edx,[rdi+ICON_Y]
        je      move_icon
        mov     edx,ecx
        mov     ecx,[rdi+ICON_X]
        jmp     move_icon

invalid:
        lea     rax,[invalid_text]
rejected:
        mov     [message],rax
        stc
        ret
accepted:
        mov     dword [editing],0
        mov     dword [action],0
        lea     rax,[changed_text]
        mov     [message],rax
        clc
        ret
field_offsets dd ICON_LABEL,ICON_PATH,ICON_ARGUMENT
