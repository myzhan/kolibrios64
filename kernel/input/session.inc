; Local shutdown, task exit and client leave share one cleanup path.
; Replay only breaks owned by this source, including E0 modifiers.
input_session_cancel:
        mov     byte [input_session_pointer_only],0
        mov     qword [input_session_owner],0
input_session_reset:
        input_enter
        xor     ebx,ebx
.next:
        test    byte [input_key_sources+rbx],4
        jz      .advance
        mov     edx,ebx
        or      edx,INPUT_SCANCODE_BREAK
        call    input_key.session
.advance:
        inc     ebx
        cmp     ebx,0x80
        jne     .extended
        mov     ebx,INPUT_RAW_E0_FLAG
.extended:
        cmp     ebx,INPUT_RAW_E0_FLAG+128
        jb      .next
        mov     byte [input_session_held],0
        mov     byte [input_session_buttons],0
        call    input_session_update_buttons
        input_leave
        ret

input_session_update_buttons:
        call    input_pointer.combined_buttons
        cmp     r10d,[input_mouse_buttons]
        je      .done
        inc     qword [input_activity_sequence]
        jmp     input_pointer.buttons
.done:
        ret
