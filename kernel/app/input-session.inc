; Called from SYS_SYSTEM with the syscall frame in R12. The BSP processes
; these calls and hardware input with interrupts masked.
app_input_session:
        app_enter
        mov     rbp,[app_task_running]
        mov     rsi,[r12+CPU_FRAME_RSI]
        mov     edx,[r12+CPU_FRAME_RDX]
        mov     ecx,[r12+CPU_FRAME_R10]
        cmp     rsi,INPUT_SESSION_OPEN
        je      .open
        cmp     rsi,INPUT_SESSION_POSITION
        je      .pointer
        cmp     rsi,INPUT_SESSION_SIMULATE
        je      .pointer
        cmp     [input_session_owner],rbp
        jne     .denied
        cmp     byte [input_session_pointer_only],0
        jne     .denied
        test    rsi,rsi
        jz      .close
        cmp     rsi,INPUT_SESSION_QUERY
        je      .ok
        cmp     rsi,INPUT_SESSION_RESET
        je      .reset
        cmp     rsi,INPUT_SESSION_KEY
        je      .key
        cmp     rsi,INPUT_SESSION_MOVE
        je      .move
        cmp     rsi,INPUT_SESSION_BUTTONS
        je      .buttons
        cmp     rsi,INPUT_SESSION_WHEEL
        jne     .invalid
        lea     eax,[rdx+127]
        cmp     eax,254
        ja      .invalid
        lea     eax,[rcx+127]
        cmp     eax,254
        ja      .invalid
        mov     qword [input_mouse_transition],0
        mov     ebx,ecx
        mov     eax,edx
        neg     eax                    ; native vertical wheel is positive down
        jz      .horizontal
        call    input_mouse_publish_wheel
.horizontal:
        mov     eax,ebx
        test    eax,eax
        jz      .ok
        call    input_mouse_publish_hwheel
        jmp     .ok
.move:
        cmp     edx,[video_logical_width]
        jae     .invalid
        cmp     ecx,[video_logical_height]
        jae     .invalid
        mov     qword [input_mouse_transition],0
        mov     [input_mouse_x],rdx
        mov     [input_mouse_y],rcx
        inc     qword [input_activity_sequence]
        jmp     .ok
.buttons:
        cmp     edx,31
        ja      .invalid
        mov     [input_session_buttons],dl
        call    input_session_update_buttons
        jmp     .ok
.key:
        cmp     edx,0x1ff
        ja      .invalid
        mov     eax,edx
        and     eax,0x7f
        jz      .invalid
        test    dl,0x80
        jnz     .release
        mov     rax,[input_kbd_used]
        sub     rax,[input_kbd_head]
        cmp     rax,INPUT_KBD_CAP-32
        jae     .busy
        mov     eax,edx
        and     eax,0x17f
        test    byte [input_key_sources+rax],4
        jnz     .publish
        cmp     byte [input_session_held],32
        jae     .busy
        inc     byte [input_session_held]
        jmp     .publish
.release:
        mov     ecx,edx
        and     ecx,0x17f
        test    byte [input_key_sources+rcx],4
        jz      .ok
        dec     byte [input_session_held]
.publish:
        call    input_key.session
        jmp     .ok
; A drag can move the focus away from its owner. The owner must still
; be able to release the buttons. Keep the USB and keypad masks intact.
.pointer:
        cmp     [input_session_owner],rbp
        jne     .open
        cmp     rsi,INPUT_SESSION_POSITION
        je      .move
        test    edx,edx
        jnz     .buttons
        cmp     byte [input_session_pointer_only],0
        je      .buttons
        mov     byte [input_session_pointer_only],0
        mov     qword [input_session_owner],0
        jmp     .buttons
.open:
        mov     rcx,[app_window_running]
        cmp     [app_window_front],rcx
        jne     .denied
        cmp     qword [desktop_menu_flag],0
        jne     .denied
        cmp     byte [rcx+window_mode],APP_WINDOW_MIN
        je      .denied
        cmp     byte [rcx+window_withdrawn],0
        jne     .denied
        test    byte [input_key_sources+1],2
        jnz     .denied
        cmp     qword [input_session_owner],0
        jne     .busy
        cmp     rsi,INPUT_SESSION_OPEN
        je      .claim
        mov     ecx,[r12+CPU_FRAME_R10]
        cmp     rsi,INPUT_SESSION_POSITION
        je      .move
        cmp     edx,31
        ja      .invalid
        test    edx,edx
        jz      .ok
        mov     [input_session_owner],rbp
        mov     byte [input_session_pointer_only],1
        jmp     .buttons
.claim:
        mov     [input_session_owner],rbp
        jmp     .ok
.close:
        mov     qword [input_session_owner],0
.reset:
        call    input_session_reset
.ok:
        xor     eax,eax
        jmp     .out
.denied:
        mov     rax,APP_EPERM
        jmp     .out
.busy:
        mov     rax,FS_EBUSY
        jmp     .out
.invalid:
        mov     rax,APP_EINVAL
.out:
        app_leave
        ret
