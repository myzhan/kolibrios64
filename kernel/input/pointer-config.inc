; Apply one bounded native setting. ECX selects it, RDX=-1 queries.
input_pointer_config:
        cmp     ecx,POINTER_SERIAL
        je      serial_mouse_config
        cmp     ecx,POINTER_SETTING_COUNT
        jae     .invalid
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
        cmp     qword [input_numpad_owner],0
        jne     .get
        push    rcx
        call    input_numpad_release_button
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
        ; At 2^26 the smallest curve (shift 20, sensitivity 0) already
        ; reaches the 1023 cap. Bound both squares before multiplication.
        cmp     rax,1 shl 26
        jb      .curve
        mov     eax,1023
        jmp     .sign
.curve:
        lea     r8,[rax+3]
        imul    r8,r8
        mov     ecx,[input_pointer_settings+POINTER_SPEED*8]
        cmp     ecx,20
        mov     esi,20
        cmova   ecx,esi
        ; Apply the speed shift after division. For nonnegative integers
        ; floor(floor(a/b)/2^n) equals floor(a/(b*2^n)).
        mov     rsi,rax
        add     rsi,[input_pointer_settings+POINTER_SENSITIVITY*8]
        imul    rsi,rsi
        mul     rsi
        shld    rdx,rax,4
        shl     rax,4
        div     r8
        shr     rax,cl
        mov     ecx,1023
        cmp     rax,rcx
        cmova   rax,rcx
        test    eax,eax
        mov     ecx,1
        cmovz   eax,ecx
.sign:
        xor     rax,r9
        sub     rax,r9
.done:
        ret

; R10=raw scan including the E0 flag. CF=1 if a NumLock keypad key was used.
input_numpad_key:
        cmp     qword [input_pointer_settings+POINTER_NUMPAD*8],0
        jne     .enabled
        cmp     qword [input_numpad_owner],0
        je      .pass
.enabled:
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
        mov     r11,rax                 ; RSI belongs to the IRQ dispatcher's LAPIC base
        sub     rax,[input_numpad_tick]
        mov     [input_numpad_tick],r11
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
        call    input_mouse_irq.unscaled
.used:
        stc
        ret
.pass:
        clc
        ret

; RBP identifies the exiting MouseMul task. MouseCfg provides an independent
; persistent way to enable the same keypad service.
input_numpad_release_owner:
        cmp     qword [input_numpad_owner],rbp
        jne     input_numpad_release_button.done
        mov     qword [input_numpad_owner],0
        cmp     qword [input_pointer_settings+POINTER_NUMPAD*8],0
        jne     input_numpad_release_button.done

input_numpad_release_button:
        cmp     byte [input_numpad_button],0
        je      .done
        mov     byte [input_numpad_button],0
        xor     edx,edx
        xor     ecx,ecx
        jmp     input_mouse_irq.unscaled
.done:
        ret

; Follow Mad Mouse's horizontal-first order. Each landing point is
; one pixel inside the opposite edge, so it is not itself a trigger.
; RDX and RCX are already clamped logical coordinates.
input_mad_mouse_jump:
        test    edx,edx
        jz      .left
        lea     eax,[rdx+1]
        cmp     eax,[video_logical_width]
        je      .right
        test    ecx,ecx
        jz      .top
        lea     eax,[rcx+1]
        cmp     eax,[video_logical_height]
        jne     .out
        mov     ecx,1
        ret
.left:
        mov     edx,[video_logical_width]
        sub     edx,2
        ret
.right:
        mov     edx,1
        ret
.top:
        mov     ecx,[video_logical_height]
        sub     ecx,2
.out:
        ret

input_pointer_maxima dq 64,64,999,1,1,0,1
assert $-input_pointer_maxima = POINTER_SETTING_COUNT*8
input_numpad_vectors db -1,1, 0,1, 1,1, 0,0, -1,0, 0,0, 1,0, 0,0, -1,-1, 0,-1, 1,-1
