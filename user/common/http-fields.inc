; Draw the visible part of the selection only while the field is editable.
macro http_paint_field x,y,editable_phase
        local plain,done
        call    http_field_view
        cmp     dword [phase],editable_phase
        ja      plain
        cmp     byte [select_all],0
        je      plain
        mov     edx,[field_column]
        shl     edx,3
        jz      plain
        canvas_box x,y,edx,16,0x266dd3
        canvas_text x,y,0xffffff,name_view
        jmp     done
plain:
        canvas_text x,y,0,name_view
        cmp     dword [phase],editable_phase
        ja      done
        mov     edi,[field_column]
        lea     edi,[rdi*8+x]
        canvas_box edi,y,1,16,0
done:
end macro

; The download fields keep byte positions in storage, glyph positions on screen.
; RDI points to the current field, EDX is the width in cells.
http_field_view:
        mov     ecx,[cursor]
        xor     r8d,r8d
.back:
        cmp     ecx,[first_col]
        jbe     .start
        cmp     r8d,edx
        jae     .start
        call    line_previous
        inc     r8d
        jmp     .back
.start:
        mov     [first_col],ecx
        mov     [field_column],r8d
        lea     rsi,[rdi+rcx]
.forward:
        cmp     ecx,[input_len]
        jae     .copy
        test    edx,edx
        jz      .copy
        call    line_next
        dec     edx
        jmp     .forward
.copy:
        sub     ecx,[first_col]
        lea     rdi,[name_view]
        rep     movsb
        mov     byte [rdi],0
        ret

; RDI = current field, ECX = mouse column, return ECX = byte offset.
http_field_position:
        mov     edx,ecx
        mov     ecx,[first_col]
.next:
        test    edx,edx
        jz      .out
        cmp     ecx,[input_len]
        jae     .out
        call    line_next
        dec     edx
        jmp     .next
.out:
        ret

if defined HTTP_UNICODE_KEYS
include 'keyboard-layout.inc'
include 'line-unicode.inc'

; Read the modifier state captured with this make, even after focus changes.
http_read_key:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        test    r9b,INPUT_ACTIVITY_CTRL
        setnz   [control_down]
        ret
else
line_unicode_key = line_edit_key
end if

http_field_key:
        cmp     byte [control_down],0
        jne     .control
        cmp     dl,0x53
        jne     line_unicode_key
        cmp     byte [select_all],0
        je      line_unicode_key
        jmp     .clear
.control:
        cmp     dl,0x1e
        je      .all
        cmp     dl,0x2f
        je      .paste
        cmp     byte [select_all],0
        je      .out
        cmp     dl,0x2e
        je      .publish
        cmp     dl,0x2d
        jne     .out
.publish:
        mov     rsi,rdi
        push    rdi
        push    rdx
        mov     edx,[input_len]
        mov     r10d,CLIPBOARD_TEXT
        mov     edi,SYSTEM_CLIP_PUSH
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdx
        pop     rdi
        test    rax,rax
        js      .bad
        cmp     dl,0x2d
        jne     .out
.clear:
        mov     byte [rdi],0
        mov     byte [select_all],0
        mov     dword [input_len],0
        mov     dword [cursor],0
        mov     dword [first_col],0
        ret
.all:
        mov     byte [select_all],1
        mov     eax,[input_len]
        mov     [cursor],eax
        mov     dword [first_col],0
.out:
        ret
.paste:
        call    paste_line
        test    eax,eax
        js      .bad
        jz      .out
        mov     dword [first_col],0
        ret
.bad:
        lea     rax,[http_field_error]
        mov     [message],rax
        ret
http_field_error db 'Clipboard operation failed.',0
