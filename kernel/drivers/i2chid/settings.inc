; [touchpad] in SYSTEM.INI. Parse on the same configuration read as the
; desktop's screen saver. Keep a copy across candidate controller resets.
i2chid_settings:
        desktop_enter
        mov     r13d,ecx
        xor     ebx,ebx
        lea     r14,[i2c_settings]
        lea     r15,[.options]
.entry:
        mov     ebp,[r15+8]
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[.section]
        mov     rdx,[r15]
        call    ini_value
        jc      .store
        test    ecx,ecx
        jz      .store
        cmp     ecx,5
        ja      .store
        xor     edx,edx
.digit:
        lodsb
        movzx   eax,al
        sub     eax,'0'
        cmp     eax,9
        ja      .store
        imul    edx,10
        add     edx,eax
        loop    .digit
        cmp     edx,[r15+12]
        ja      .store
        test    ebx,ebx
        jnz     .step
        cmp     edx,10
        jb      .store
.step:
        cmp     ebx,3
        jne     .accept
        test    edx,edx
        jnz     .accept
        inc     edx
.accept:
        mov     ebp,edx
.store:
        mov     [r14+rbx*4],ebp
        mov     [i2c_context+I2C_CONFIG+rbx*4],ebp
        add     r15,16
        inc     ebx
        cmp     ebx,10
        jb      .entry
        desktop_leave
        ret
.section db 'touchpad',0
.options:
        dq .speed
        dd 100,1000
        dq .jitter
        dd 1,1000
        dq .jitter_buttons
        dd 45,1000
        dq .scroll_step
        dd 64,65535
        dq .scroll_invert
        dd 0,1
        dq .tap_enable
        dd 1,1
        dq .tap_drag
        dd 1,1
        dq .right_click
        dd 1,3
        dq .button_zone
        dd 15,100
        dq .right_split
        dd 50,100
.speed db 'speed',0
.jitter db 'jitter',0
.jitter_buttons db 'jitter_buttons',0
.scroll_step db 'scroll_step',0
.scroll_invert db 'scroll_invert',0
.tap_enable db 'tap_enable',0
.tap_drag db 'tap_drag',0
.right_click db 'right_click',0
.button_zone db 'button_zone',0
.right_split db 'right_split',0
