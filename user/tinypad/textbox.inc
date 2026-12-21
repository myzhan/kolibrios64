; Bottom dialog textbox, adapted from TinyPad tp-tbox.asm. Positions are
; byte offsets in the CP866 input or ASCII path, including a possible EOF
; caret. Keep the dialog selection independent of the editor selection.
PROMPT_COLS = (CLIENT_W - 12) / 8

prompt_reset:
        xor     ecx, ecx
        mov     dword [prompt_left], ecx
        mov     [prompt_anchor], ecx
        lea     rdi, [input_path]
        cmp     byte [prompt], PROMPT_FIND
        je      .query
        cmp     byte [prompt], PROMPT_REPLACE_FIND
        jne     .empty
.query:
        ; tp-key.asm key.ctrl_f recalls and selects the previous query.
        lea     rsi, [search_text]
        mov     ecx, [search_length]
        rep     movsb
        mov     ecx, [search_length]
.empty:
        mov     byte [rdi], 0
        mov     [path_length], ecx
        mov     [prompt_pos], ecx
        mov     qword [message], 0
        ret

prompt_range:
        mov     ecx, [prompt_pos]
        mov     edx, [prompt_anchor]
        cmp     ecx, edx
        jbe     .done
        xchg    ecx, edx
.done:
        ret

; EDX = scan code, AL = input byte. Handle dialog-local shortcuts only.
prompt_edit:
        mov     [typed_byte], al
        mov     eax, [prompt_pos]
        cmp     edx, 0x147
        je      .home
        cmp     edx, 0x14f
        je      .end
        cmp     edx, 0x14b
        je      .left
        cmp     edx, 0x14d
        je      .right
        cmp     edx, 0x0e
        je      .backspace
        cmp     edx, 0x153
        je      .delete
        test    dword [modifiers], CTRL_MASK
        jz      .insert
        cmp     edx, 0x1e
        jne     .done
        mov     dword [prompt_anchor], 0
        mov     eax, [path_length]
        mov     [prompt_pos], eax
        ret
.home:
        xor     eax, eax
        jmp     .move
.end:
        mov     eax, [path_length]
        jmp     .move
.left:
        test    eax, eax
        jz      .move
        dec     eax
        jmp     .move
.right:
        cmp     eax, [path_length]
        jae     .move
        inc     eax
.move:
        mov     [prompt_pos], eax
        test    dword [modifiers], SHIFT_MASK
        jnz     .done
        mov     [prompt_anchor], eax
.done:
        ret
.backspace:
        call    prompt_range
        cmp     ecx, edx
        jne     .erase
        test    ecx, ecx
        jz      .done
        dec     ecx
        jmp     .erase
.delete:
        call    prompt_range
        cmp     ecx, edx
        jne     .erase
        cmp     edx, [path_length]
        jae     .done
        inc     edx
.erase:
        mov     byte [typed_byte], 0
        jmp     .replace
.insert:
        mov     al, [typed_byte]
        cmp     al, 32
        jb      .done
        cmp     al, 127
        je      .done
        jb      .allowed
        cmp     byte [prompt], PROMPT_FIND
        jb      .done
.allowed:
        call    prompt_range
        cmp     ecx, edx
        jne     .replace
        cmp     dword [path_length], PATH_CAPACITY
        jae     .done
.replace:
        ; Stage the suffix (including its NUL) in the idle editor scratch.
        mov     r8d, ecx
        mov     r9d, [path_length]
        sub     r9d, edx
        lea     rsi, [input_path]
        add     rsi, rdx
        lea     rdi, [edit_tail]
        lea     ecx, [r9+1]
        rep     movsb
        lea     rdi, [input_path]
        add     rdi, r8
        mov     al, [typed_byte]
        test    al, al
        jz      .tail
        stosb
        inc     r8d
.tail:
        lea     rsi, [edit_tail]
        lea     ecx, [r9+1]
        rep     movsb
        mov     [prompt_pos], r8d
        mov     [prompt_anchor], r8d
        add     r8d, r9d
        mov     [path_length], r8d
        mov     qword [replace_status], 0
        cmp     byte [prompt], PROMPT_REPLACE_FIND
        jne     .changed
        mov     byte [replace_repeat], 0
.changed:
        mov     qword [message], 0
        ret

paint_prompt:
        mov     r12d, 12
        mov     r13d, 298
        mov     r14d, PROMPT_COLS
paint_active_field:
        mov     eax, [prompt_pos]
        mov     ecx, [prompt_left]
        cmp     ecx, eax
        cmova   ecx, eax
        lea     edx, [rcx+r14]
        cmp     eax, edx
        jb      .visible
        lea     ecx, [rax+1]
        sub     ecx, r14d
.visible:
        mov     [prompt_left], ecx
        call    prompt_range
        mov     eax, [prompt_left]
        cmp     ecx, eax
        cmovb   ecx, eax
        lea     esi, [rax+r14]
        cmp     edx, esi
        cmova   edx, esi
        sub     edx, ecx
        jbe     .text
        sub     ecx, eax
        lea     edi, [rcx*8+r12]
        shl     edx, 3
        mov     esi, r13d
        mov     r8d, 16
        mov     ecx, COLOR_SELECTED
        call    fill_box
.text:
        mov     edi, r12d
        mov     esi, r13d
        mov     edx, COLOR_TEXT
        mov     eax, [prompt_left]
        lea     rcx, [input_path]
        add     rcx, rax
        mov     r8d, [path_length]
        sub     r8d, eax
        call    draw_field_text
        mov     eax, [prompt_pos]
        sub     eax, [prompt_left]
        lea     edi, [rax*8+r12]
        lea     esi, [r13+14]
        mov     edx, 7
        mov     r8d, 1
        mov     ecx, COLOR_TITLE
        jmp     fill_box

; RCX points at the visible text, R8D = remaining bytes. Clip the
; temporary view before drawing so long input cannot cover dialog buttons.
draw_field_text:
        cmp     r8d, r14d
        jbe     draw_text
        lea     r8, [rcx+r14]
        push    r8
        movzx   eax, byte [r8]
        push    rax
        mov     byte [r8], 0
        call    draw_text
        pop     rax
        pop     r8
        mov     [r8], al
        ret
