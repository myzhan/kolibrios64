; Apply one bounded native setting. ECX selects it, RDX=-1 queries.
input_pointer_config:
        cmp     ecx,POINTER_SERIAL
        je      serial_mouse_config
        ja      .invalid
        lea     r8,[input_pointer_settings]
        cmp     rdx,-1
        je      .get
        lea     rax,[input_pointer_maxima]
        cmp     rdx,[rax+rcx*8]
        ja      .invalid
        mov     [r8+rcx*8],rdx
        cmp     ecx,POINTER_NUMPAD
        jne     .get
        test    edx,edx
        jnz     .get
        cmp     byte [input_numpad_button],0
        je      .get
        mov     byte [input_numpad_button],0
        push    rcx
        xor     edx,edx
        xor     ecx,ecx
        movzx   r10d,byte [input_pointer_physical]
        call    input_mouse_irq.unscaled
        pop     rcx
        lea     r8,[input_pointer_settings]
.get:
        mov     rax,[r8+rcx*8]
        ret
.invalid:
        mov     rax,-1
        ret

; Signed relative delta in RAX. Match the existing 1:1 native pointer at
; divider 4/sensitivity 3. Changes use the ratio of the stock quadratic
; acceleration curves so sensitivity is strongest for short movements.
input_pointer_scale:
        test    rax,rax
        jz      .done
        mov     r9,rax
        sar     r9,63
        xor     rax,r9
        sub     rax,r9
        lea     r8,[rax+3]
        imul    r8,r8
        mov     ecx,[input_pointer_settings+POINTER_SPEED*8]
        cmp     ecx,20
        mov     esi,20
        cmova   ecx,esi
        shl     r8,cl
        mov     rsi,rax
        add     rsi,[input_pointer_settings+POINTER_SENSITIVITY*8]
        imul    rsi,rsi
        imul    rax,rsi
        shl     rax,4
        xor     edx,edx
        div     r8
        mov     ecx,1023
        cmp     rax,rcx
        cmova   rax,rcx
        test    eax,eax
        mov     ecx,1
        cmovz   eax,ecx
        xor     rax,r9
        sub     rax,r9
.done:
        ret

; R10=raw scan including the E0 flag. CF=1 if a NumLock keypad key was used.
input_numpad_key:
        cmp     qword [input_pointer_settings+POINTER_NUMPAD*8],0
        je      .pass
        cmp     r10d,0xcc                ; release a held KP5 even after NumLock toggles
        jne     .numlock
        cmp     byte [input_numpad_button],0
        jne     .button
.numlock:
        test    byte [input_kbd_mods],INPUT_MOD_NUM
        jz      .pass
        mov     eax,r10d
        and     eax,not INPUT_SCANCODE_BREAK
        sub     eax,0x47
        cmp     eax,10
        ja      .pass
        cmp     eax,3                   ; keypad minus and plus remain keys
        je      .pass
        cmp     eax,7
        je      .pass
        cmp     eax,5
        je      .button
        test    r10d,INPUT_SCANCODE_BREAK
        jnz     .used
        lea     rdx,[input_numpad_vectors]
        movsx   ecx,byte [rdx+rax*2+1]
        movsx   edx,byte [rdx+rax*2]
        mov     rax,[irq_tick_count]
        mov     rsi,rax
        sub     rax,[input_numpad_tick]
        mov     [input_numpad_tick],rsi
        cmp     rax,[input_pointer_settings+POINTER_SENSITIVITY*8]
        ja      .motion
        mov     eax,[input_pointer_settings+POINTER_SPEED*8]
        shl     eax,2
        test    eax,eax
        jz      .motion
        imul    edx,eax
        imul    ecx,eax
        jmp     .motion
.button:
        test    r10d,INPUT_SCANCODE_BREAK
        setz    [input_numpad_button]
        xor     edx,edx
        xor     ecx,ecx
.motion:
        movsxd  rdx,edx
        movsxd  rcx,ecx
        movzx   r10d,byte [input_pointer_physical]
        call    input_mouse_irq.unscaled
.used:
        stc
        ret
.pass:
        clc
        ret

input_pointer_maxima dq 64,64,999,1,1
input_numpad_vectors db -1,1, 0,1, 1,1, 0,0, -1,0, 0,0, 1,0, 0,0, -1,-1, 0,-1, 1,-1
